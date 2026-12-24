#pragma once

#include <bits/stdc++.h>
using namespace std;

class Payment{
  private:
  string paymentId;
  double amount;
  string paymentMode;
  string provider;
  string status;

  public:
  Payment(string paymentId, double amount, string paymentMode, string provider, string status){
    this->paymentId = paymentId;
    this->amount = amount;
    this->paymentMode = paymentMode;
    this->provider = provider;
    this->status = status;
  }
  // Getters
    string getPaymentId(){
        return paymentId;
    }
    string getPaymentMode(){
        return paymentMode;
    }
    double getAmount(){
        return amount;
    }
    string getProvider(){
        return provider;
    }
    string getStatus(){
        return status;
    }

};
