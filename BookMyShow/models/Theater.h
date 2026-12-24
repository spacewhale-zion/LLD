#pragma once
#include <bits/stdc++.h>
#include "City.h"
#include "Screen.h"
using namespace std;
class Theater {
    string theaterId, name;
    shared_ptr<City> city;
    vector<shared_ptr<Screen>> screens;
public:
    Theater(string id, string n, shared_ptr<City> c) : theaterId(move(id)), name(move(n)), city(move(c)) {}
    string getTheaterId() { return theaterId; }
    string getName() { return name; }
    shared_ptr<City> getCity() { return city; }
    void addScreen(shared_ptr<Screen> screen) { screens.push_back(move(screen)); }
    const vector<shared_ptr<Screen>>& getScreens() const { return screens; }
};
