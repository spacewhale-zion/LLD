#include<bits/stdc++.h>
using namespace std;


class Movie{
 private:
    string movieId;
    string name;
    string director;
    int durationMins; 

public:
    Movie(string movieId, string name, string director, int durationMins) {
        this->movieId = movieId;
        this->name = name;
        this->director = director;
        this->durationMins = durationMins;
    }
    // Getters
    string getMovieId() {
        return movieId;
    }
    string getName() {
        return name;
    }
    string getDirector() {
        return director;
    }
    int getDurationMins() {
        return durationMins;
    }
};
#pragma once
