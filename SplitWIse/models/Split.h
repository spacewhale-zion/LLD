#include<bits/stdc++.h>
using namespace std;

#include "Split.h"
#include "User.h"
#include "../enums\SplitType.h"

class Split{
    private:
     shared_ptr<User> user;
     double amount;
    public:
    Split(shared_ptr<User> user, double amount) : user(user), amount(amount) {}
    shared_ptr<User> getUser(){
        return user;
    }
    double getAmount(){
        return amount;
    }
    void setAmount(double amt){
        amount=amt;
    }
};

class EqualSplit : public Split{
    public:
    EqualSplit(shared_ptr<User> user, double amount) : Split(user, amount) {}
};

class ExactSplit : public Split{
    public:
    ExactSplit(shared_ptr<User> user, double amount) : Split(user, amount) {}
};
class PercentSplit : public Split{
    private:
    double percent;
    public:
    PercentSplit(shared_ptr<User> user, double amount, double percent) : Split(user, amount), percent(percent) {}
    double getPercent(){
        return percent;
    }
};