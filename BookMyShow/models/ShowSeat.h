#pragma once
#include<bits/stdc++.h>
using namespace std;

#include "../Enums/SeatEnum.h"
#include "Seat.h"

class ShowSeat{

    private:
    shared_ptr<Seat> seat;
    string showId;
    SeatStatus seatStatus;
    double price;
    string lockedByUserId; // User who has locked the seat
    chrono::steady_clock::time_point lockedAt;
    
    public:

    ShowSeat(shared_ptr<Seat> seat, string showId, double price) {
        this->seat = seat;
        this->showId = showId;
        this->seatStatus = SeatStatus::AVAILABLE;
        this->price = price;
        this->lockedByUserId = "";
        this->lockedAt = chrono::steady_clock::now();
    }
    shared_ptr<Seat> getSeat() {
        return seat;
    }
    string getShowId() {
        return showId;
    }
    SeatStatus getSeatStatus() {
        return seatStatus;
    }
    double getPrice() {
        return price;
    }
    string getLockedByUserId() {
        return lockedByUserId;
    }
    chrono::steady_clock::time_point getLockedAt() {
        return lockedAt;
    }

    bool isLockExpired(int timeoutSec){
       if(seatStatus != SeatStatus::LOCKED) return false;
       auto elaspsed=chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now() - lockedAt).count();
         return elaspsed > timeoutSec;
    }

    void lock(string userId){
        seatStatus=SeatStatus::LOCKED;
        lockedByUserId=userId;
        lockedAt=chrono::steady_clock::now();
    }

    void unlock(){
        seatStatus=SeatStatus::AVAILABLE;
        lockedByUserId="";
    }

    void book(){
        seatStatus=SeatStatus::BOOKED;
        
    }
};


#pragma once
