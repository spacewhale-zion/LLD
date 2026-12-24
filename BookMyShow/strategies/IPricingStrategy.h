#include<bits/stdc++.h>
using namespace std;

#include "../Enums/SeatEnum.h"


class IPricingStrategy {

    public:
    virtual double calculateBasePrice(SeatType seatType)=0;
    ~IPricingStrategy()=default;
};

class SeatTypePricingStrategy :public IPricingStrategy {
   private:
    unordered_map<SeatType,double> basePrices;
   public:
   
   SeatTypePricingStrategy(){
    basePrices[SeatType::SILVER] = 100.0;
    basePrices[SeatType::GOLD] = 200.0;
    basePrices[SeatType::PLATINUM] = 300.0;
   }

    double calculateBasePrice(SeatType seatType) override {
          return basePrices[seatType];
     }
};
#pragma once
