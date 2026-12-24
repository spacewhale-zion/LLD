#include<bits/stdc++.h>
using namespace std;

#include "../Enums/BookingEnum.h"
#include "Show.h"
#include "ShowSeat.h"
#include "User.h"
#include "Payment.h"


class Booking{
    string bookingId;
    shared_ptr<User> user;
    shared_ptr<Show> show;
    vector<shared_ptr<ShowSeat>> seats;
    double baseAmount;
    double discountAmount;
    double finalAmount;
    shared_ptr<Payment>payment;
    BookingStatus status;
    string promoCode;

    public:
    Booking(string bookingId, shared_ptr<User> user, shared_ptr<Show> show, vector<shared_ptr<ShowSeat>> seats, double baseAmount, double discountAmount, string promoCode){
        this->bookingId = bookingId;
        this->user = user;
        this->show = show;
        this->seats = seats;
        this->baseAmount = baseAmount;
        this->discountAmount = discountAmount;
        this->finalAmount = baseAmount - discountAmount;
        this->payment = nullptr;
        this->status = BookingStatus::CREATED;
        this->promoCode = promoCode;
    }
    
    void confirmBooking(shared_ptr<Payment> p){
        payment=move(p);
        status=BookingStatus::CONFIRMED;
    }

    void expireBooking(){
        status=BookingStatus::EXPIRED;
    }

    // Getters
    string getBookingId(){
        return bookingId;
    }
    shared_ptr<User> getUser(){
        return user;
    }
    shared_ptr<Show> getShow(){
        return show;
    }
    vector<shared_ptr<ShowSeat>> getSeats(){
        return seats;
    }
    double getBaseAmount(){
        return baseAmount;
    }
    double getDiscountAmount(){
        return discountAmount;
    }
    double getFinalAmount(){
        return finalAmount;
    }
    shared_ptr<Payment> getPayment(){
        return payment;
    }
    BookingStatus getStatus(){
        return status;
    }
    string getPromoCode(){
        return promoCode;
    }

};
