#pragma once

#include <bits/stdc++.h>

using namespace std;

class IKeyGenerationStrategy {
public:
    virtual string generateKey() = 0;
    virtual ~IKeyGenerationStrategy() = default;
};

class Base62KeyGenerationStrategy : public IKeyGenerationStrategy {
private:
    atomic<long long> counter;
    const string base62Chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

public:
    Base62KeyGenerationStrategy() : counter(0) {}

    string generateKey() override {
        unsigned long long currentCounter = counter++;
        string key;

        do {
            key.push_back(base62Chars[currentCounter % 62]);
            currentCounter /= 62;
        } while (currentCounter > 0);

        reverse(key.begin(), key.end());
        return key;
    }
};