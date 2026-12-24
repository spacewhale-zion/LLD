#include<bits/stdc++.h>
using namespace std;

#include "Screen.h"
#include "Movie.h"

class Show{
    private:
    string showId;
    shared_ptr<Movie> movie;
    shared_ptr<Screen> screen;
    string startTime;
    
    public:
    Show(string showId, shared_ptr<Movie> movie, shared_ptr<Screen> screen, string startTime) {
        this->showId = showId;
        this->movie = movie;
        this->screen = screen;
        this->startTime = startTime;
    }

    string getShowId() {
        return showId;
    }
    shared_ptr<Movie> getMovie() {
        return movie;
    }
    shared_ptr<Screen> getScreen() {
        return screen;
    }
    string getStartTime() {
        return startTime;
    }
};
#pragma once
