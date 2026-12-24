#include<bits/stdc++.h>
using namespace std;

#include "../Enums/SeatEnum.h"

class Seat{
    
    private:
    string seatId;
    int row;
    int seatNumber;
    SeatType seatType;
    public:
    Seat(string seatId, int row, int seatNumber, SeatType seatType) {
        this->seatId = seatId;
        this->row = row;
        this->seatNumber = seatNumber;
        this->seatType = seatType;
    }
    string getSeatId() {
        return seatId;
    }
    int getRow() {
        return row;
    }
    int getSeatNumber() {
        return seatNumber;
    }
    SeatType getSeatType() {
        return seatType;
    }
};
#pragma once
