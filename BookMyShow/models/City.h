#include<bits/stdc++.h>
using namespace std;

class City {
    private:
    string cityId;
    string name;
    string state;
    public:
    City(string cityId, string name, string state) {
        this->cityId = cityId;
        this->name = name;
        this->state = state;
    }
    string getCityId() {
        return cityId;
    }
    string getName() {
        return name;
    }
    string getState() {
        return state;
    }
};
#pragma once
