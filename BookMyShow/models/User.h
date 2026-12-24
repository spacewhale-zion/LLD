#include<bits/stdc++.h>
using namespace std;

class User{
  private:
  string userId;
  string name;
  string phone;
  string email;
  public:
    User(string userId, string name, string phone, string email) {
        this->userId = userId;
        this->name = name;
        this->phone = phone;
        this->email = email;
    }
    string getUserId() {
        return userId;
    }
    string getName() {
        return name;
    }
    string getPhone() {
        return phone;
    }
    string getEmail() {
        return email;
    }
};
#pragma once
