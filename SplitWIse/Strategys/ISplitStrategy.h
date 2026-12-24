#include<bits/stdc++.h>
using namespace std;

#include "Split.h"
#include "User.h"
#include "../enums\SplitType.h"

class ISplitStrategy{
    public:
    virtual bool validateAndCompute(double totalAmount, vector<shared_ptr<Split>> splits) = 0;
};

class EqualSplitStrategy : public ISplitStrategy{
    public:
    bool validateAndCompute(double totalAmount, vector<shared_ptr<Split>> splits) override{
        if (splits.empty()) return false;
        int n = splits.size();
        // Round to 2 decimal places and adjust remainder on the first split
        double baseShare = floor((totalAmount / n) * 100.0) / 100.0;
        double remainder = round((totalAmount - baseShare * n) * 100.0) / 100.0;

        for (int i = 0; i < n; ++i) {
            splits[i]->setAmount(baseShare + (i == 0 ? remainder : 0.0));
        }
        return true;
    }
};

class ExactSplitStrategy : public ISplitStrategy{
    public:
    bool validateAndCompute(double totalAmount, vector<shared_ptr<Split>> splits) override{
        double sum = 0.0;
        for (const auto& s : splits) {
            if (s->getAmount() < 0) return false;
            sum += s->getAmount();
        }
        return fabs(sum - totalAmount) < 1e-6;
    }
};

class PercentSplitStrategy : public ISplitStrategy{
    public:
    bool validateAndCompute(double totalAmount, vector<shared_ptr<Split>>& splits) override {
        double totalPercent = 0.0;
        for (auto& s : splits) {
            auto pctSplit = dynamic_pointer_cast<PercentSplit>(s);
            if (!pctSplit || pctSplit->getPercent() < 0) return false;
            totalPercent += pctSplit->getPercent();
            double computedAmount = round((totalAmount * pctSplit->getPercent() / 100.0) * 100.0) / 100.0;
            pctSplit->setAmount(computedAmount);
        }
        return fabs(totalPercent - 100.0) < 1e-6;
    }
};