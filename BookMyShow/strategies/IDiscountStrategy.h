#include<bits/stdc++.h>
using namespace std;

#include "../Enums/SeatEnum.h"

class IDiscountStrategy{
    public:
    virtual double calculateDiscount(double amount,string code)=0;
    virtual ~IDiscountStrategy()=default;
};

class FlatDiscountStrategy : public IDiscountStrategy {
private:
    double flatAmount;

public:
    FlatDiscountStrategy(double flatAmount) {
        this->flatAmount = flatAmount;
    }

    double calculateDiscount(double amount,string code) override {
        if (code=="FLAT") {
            return min(amount, flatAmount);
        }
        return 0.0;
    }
};

class PercentageDiscountStrategy : public IDiscountStrategy {
private:
    double percentage;

public:
    PercentageDiscountStrategy(double percentage) {
        this->percentage = percentage;
    }

    double calculateDiscount(double amount,string code) override {
        if (code=="PERCENTAGE") {
            return min(amount, (amount * percentage) / 100.0);
        }
        return 0.0;
    }
};
#pragma once
