#include<bits/stdc++.h>
using namespace std;

#include "../Enums/SeatEnum.h"
#include "Seat.h"

class Screen{

    private:
    string screenId;
    string name;
    vector<shared_ptr<Seat>> seats;
    public:
    Screen(string screenId, string name, vector<shared_ptr<Seat>> seats = {}) {
        this->screenId = screenId;
        this->name = name;
        this->seats = seats;
    }

    string getScreenId() {
        return screenId;
    }
    string getName() {
        return name;
    }
    
    void addSeat(shared_ptr<Seat> seat) {
        seats.push_back(seat);
    }

    const vector<shared_ptr<Seat>>& getSeats() const { return seats; }
};
#pragma once
