#pragma once
#include <bits/stdc++.h>
#include <windows.h>
#include "../models/ShowSeat.h"
#include "../models/Booking.h"
#include "../models/Payment.h"
#include "../strategies/IPricingStrategy.h"
#include "../strategies/IDiscountStrategy.h"
#include "../strategies/IPaymentStrategy.h"
using namespace std;

class BmsMutex {
    CRITICAL_SECTION section;
public:
    BmsMutex() { InitializeCriticalSection(&section); }
    ~BmsMutex() { DeleteCriticalSection(&section); }
    void lock() { EnterCriticalSection(&section); }
    void unlock() { LeaveCriticalSection(&section); }
};

class BookMyShowService {
    unordered_map<string, shared_ptr<Show>> shows;
    unordered_map<string, unordered_map<string, shared_ptr<ShowSeat>>> showSeats;
    unordered_map<string, shared_ptr<Booking>> bookings;
    unordered_map<string, shared_ptr<BmsMutex>> showMutexes;
    BmsMutex globalMutex, logMutex;
    shared_ptr<IPricingStrategy> pricingStrategy;
    shared_ptr<IDiscountStrategy> discountStrategy;
    int lockTimeoutSec;
    atomic<int> bookingCounter{100}, paymentCounter{1000};

    shared_ptr<BmsMutex> getShowMutex(const string& id) {
        lock_guard<BmsMutex> guard(globalMutex);
        auto& m = showMutexes[id];
        if (!m) m = make_shared<BmsMutex>();
        return m;
    }
public:
    BookMyShowService(shared_ptr<IPricingStrategy> p, shared_ptr<IDiscountStrategy> d, int timeout)
        : pricingStrategy(move(p)), discountStrategy(move(d)), lockTimeoutSec(timeout) {}

    void addShow(const shared_ptr<Show>& show) {
        auto m = getShowMutex(show->getShowId());
        lock_guard<BmsMutex> guard(*m);
        shows[show->getShowId()] = show;
        for (const auto& seat : show->getScreen()->getSeats())
            showSeats[show->getShowId()][seat->getSeatId()] = make_shared<ShowSeat>(seat, show->getShowId(), pricingStrategy->calculateBasePrice(seat->getSeatType()));
    }

    vector<shared_ptr<ShowSeat>> getAvailableSeats(const string& showId) {
        auto m = getShowMutex(showId); lock_guard<BmsMutex> guard(*m);
        vector<shared_ptr<ShowSeat>> result;
        auto it = showSeats.find(showId); if (it == showSeats.end()) return result;
        for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
            auto seat = entry->second;
            if (seat->isLockExpired(lockTimeoutSec)) seat->unlock();
            if (seat->getSeatStatus() == SeatStatus::AVAILABLE) result.push_back(seat);
        }
        return result;
    }

    shared_ptr<Booking> createBooking(const shared_ptr<User>& user, const string& showId, const vector<string>& ids, const string& promoCode = "") {
        auto showIt = shows.find(showId); if (!user || showIt == shows.end() || ids.empty()) return nullptr;
        auto m = getShowMutex(showId); lock_guard<BmsMutex> guard(*m);
        vector<shared_ptr<ShowSeat>> selected;
        unordered_set<string> unique;
        for (const auto& id : ids) {
            auto it = showSeats[showId].find(id);
            if (it == showSeats[showId].end() || !unique.insert(id).second) return nullptr;
            auto seat = it->second;
            if (seat->isLockExpired(lockTimeoutSec)) seat->unlock();
            if (seat->getSeatStatus() != SeatStatus::AVAILABLE) {
                lock_guard<BmsMutex> log(logMutex); cout << "[Booking Refused] Seat " << id << " is not available.\n"; return nullptr;
            }
            selected.push_back(seat);
        }
        double total = 0;
        for (auto& seat : selected) { seat->lock(user->getUserId()); total += seat->getPrice(); }
        double discount = discountStrategy->calculateDiscount(total, promoCode);
        string id = "BMS-" + to_string(++bookingCounter);
        auto booking = make_shared<Booking>(id, user, showIt->second, selected, total, discount, promoCode);
        bookings[id] = booking;
        { lock_guard<BmsMutex> log(logMutex); cout << "[Seats Locked] User " << user->getName() << " locked " << ids.size() << " seat(s) for Booking " << id << " (Total: Rs. " << booking->getFinalAmount() << ")\n"; }
        return booking;
    }

    bool confirmPayment(const string& bookingId, IPaymentStrategy& method) {
        auto it = bookings.find(bookingId); if (it == bookings.end()) return false;
        auto booking = it->second;
        auto m = getShowMutex(booking->getShow()->getShowId()); lock_guard<BmsMutex> guard(*m);
        if (booking->getStatus() != BookingStatus::CREATED) return false;
        for (const auto& seat : booking->getSeats()) {
            if (seat->getSeatStatus() != SeatStatus::LOCKED || seat->getLockedByUserId() != booking->getUser()->getUserId() || seat->isLockExpired(lockTimeoutSec)) {
                for (const auto& s : booking->getSeats()) if (s->getSeatStatus() == SeatStatus::LOCKED && s->getLockedByUserId() == booking->getUser()->getUserId()) s->unlock();
                booking->expireBooking();
                lock_guard<BmsMutex> log(logMutex); cout << "[Payment Failed] Seat lock expired for Booking " << bookingId << ".\n"; return false;
            }
        }
        if (!method.pay(booking->getFinalAmount())) {
            for (const auto& seat : booking->getSeats()) seat->unlock(); booking->expireBooking(); return false;
        }
        auto payment = make_shared<Payment>("PAY-" + to_string(++paymentCounter), booking->getFinalAmount(), method.getPaymentMethod(), method.getProviderName(), "SUCCESS");
        for (const auto& seat : booking->getSeats()) seat->book();
        booking->confirmBooking(payment);
        { lock_guard<BmsMutex> log(logMutex); cout << "[Payment Confirmed] Payment successful for Booking " << bookingId << ".\n"; }
        return true;
    }
};
