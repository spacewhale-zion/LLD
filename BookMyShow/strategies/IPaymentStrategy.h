#pragma once
#include <bits/stdc++.h>
#include "../providers/IUPIProvider.h"
using namespace std;
class IPaymentStrategy {
public:
    virtual bool pay(double amount) = 0;
    virtual string getPaymentMethod() const = 0;
    virtual string getProviderName() const = 0;
    virtual ~IPaymentStrategy() = default;
};
class UpiPaymentStrategy : public IPaymentStrategy {
    string upiId;
    shared_ptr<IUpiProvider> provider;
public:
    UpiPaymentStrategy(string id, string providerName) : upiId(move(id)) {
        if (providerName == "Paytm") provider = make_shared<PaytmProvider>();
        else if (providerName == "PhonePe") provider = make_shared<PhonePeProvider>();
        else provider = make_shared<GPayProvider>();
    }
    bool pay(double amount) override { return upiId.find('@') != string::npos && provider->executePayment(upiId, amount); }
    string getPaymentMethod() const override { return "UPI"; }
    string getProviderName() const override { return provider->getProviderName(); }
};
