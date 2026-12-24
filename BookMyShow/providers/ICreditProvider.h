#pragma once

#include <bits/stdc++.h>
using namespace std;

class ICreditCardProvider {

    public:
    virtual bool executePayment(const string& cardNumber, double amount) = 0;
    virtual string getProviderName() const = 0;
    virtual ~ICreditCardProvider() = default;
};

class HDFCProvider : public ICreditCardProvider {

    public:
    bool executePayment(const string& cardNumber, double amount) override {
        // HDFC-specific SDK / API call goes here
        cout << "  [HDFC API] Processing Rs. " << amount << " for card " << cardNumber << "\n";
        return true;
    }

    string getProviderName() const override { return "HDFC"; }
};

class ICICIProvider : public ICreditCardProvider {

    public:
    bool executePayment(const string& cardNumber, double amount) override {
        // ICICI-specific SDK / API call goes here
        cout << "  [ICICI API] Processing Rs. " << amount << " for card " << cardNumber << "\n";
        return true;
    }

    string getProviderName() const override { return "ICICI"; }
};

class SBIProvider : public ICreditCardProvider {

    public:
    bool executePayment(const string& cardNumber, double amount) override {
        // SBI-specific SDK / API call goes here
        cout << "  [SBI API] Processing Rs. " << amount << " for card " << cardNumber << "\n";
        return true;
    }

    string getProviderName() const override { return "SBI"; }
};