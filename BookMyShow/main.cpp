#include <bits/stdc++.h>
#include <windows.h>
#include "models/City.h"
#include "models/Theater.h"
#include "models/Movie.h"
#include "models/Show.h"
#include "models/User.h"
#include "strategies/IPricingStrategy.h"
#include "strategies/IDiscountStrategy.h"
#include "strategies/IPaymentStrategy.h"
#include "services/BookMyShowService.h"
using namespace std;
int main() {
    auto city = make_shared<City>("C1", "Patna", "Bihar");
    auto theater = make_shared<Theater>("T1", "PVR Patna One", city);
    auto screen = make_shared<Screen>("S1", "Audi 1");
    screen->addSeat(make_shared<Seat>("A1",1,1,SeatType::SILVER));
    screen->addSeat(make_shared<Seat>("A2",1,2,SeatType::SILVER));
    screen->addSeat(make_shared<Seat>("B1",2,1,SeatType::GOLD));
    screen->addSeat(make_shared<Seat>("B2",2,2,SeatType::GOLD));
    theater->addScreen(screen);
    auto movie = make_shared<Movie>("M1", "Interstellar", "Christopher Nolan", 169);
    auto show = make_shared<Show>("SHOW-101", movie, screen, "06:30 PM");
    // A short TTL keeps the expiry demo quick in constrained runners.
    BookMyShowService service(make_shared<SeatTypePricingStrategy>(), make_shared<FlatDiscountStrategy>(100), 0);
    service.addShow(show);
    auto u1=make_shared<User>("U1","Aryan","9999999991","aryan@email.com");
    auto u2=make_shared<User>("U2","Rohan","9999999992","rohan@email.com");
    UpiPaymentStrategy p1("aryan@paytm","Paytm"), p2("rohan@phonepe","PhonePe");
    shared_ptr<Booking> b1,b2;
    b1=service.createBooking(u1,"SHOW-101",{"A1","A2"},"FLAT");
    b2=service.createBooking(u2,"SHOW-101",{"A2","B1"});
    if (b1) service.confirmPayment(b1->getBookingId(),p1);
    if (b2) service.confirmPayment(b2->getBookingId(),p2);
    cout << "\n=== Lock expiry scenario ===\n";
    auto slow=service.createBooking(u2,"SHOW-101",{"B2"});
    if(slow){ Sleep(1100); service.confirmPayment(slow->getBookingId(),p2); auto fast=service.createBooking(u1,"SHOW-101",{"B2"}); if(fast) service.confirmPayment(fast->getBookingId(),p1); }
}
