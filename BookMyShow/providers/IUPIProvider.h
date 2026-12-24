#pragma once

#include <bits/stdc++.h>
using namespace std;

class IUpiProvider {
public:
    virtual bool executePayment(const string& upiId, double amount) = 0;
    virtual string getProviderName() const = 0;
    virtual ~IUpiProvider() = default;
};

class PaytmProvider : public IUpiProvider {
public:
    bool executePayment(const string& upiId, double amount) override {
        // Paytm-specific SDK / API call goes here
        cout << "  [Paytm API] Processing Rs. " << amount << " for " << upiId << "\n";
        return true;
    }

    string getProviderName() const override { return "Paytm"; }
};

class PhonePeProvider : public IUpiProvider {
public:
    bool executePayment(const string& upiId, double amount) override {
        // PhonePe-specific SDK / API call goes here
        cout << "  [PhonePe API] Processing Rs. " << amount << " for " << upiId << "\n";
        return true;
    }

    string getProviderName() const override { return "PhonePe"; }
};

class GPayProvider : public IUpiProvider {
public:
    bool executePayment(const string& upiId, double amount) override {
        // Google Pay-specific SDK / API call goes here
        cout << "  [GPay API] Processing Rs. " << amount << " for " << upiId << "\n";
        return true;
    }

    string getProviderName() const override { return "GPay"; }
};