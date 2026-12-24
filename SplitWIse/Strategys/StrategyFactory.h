
#include<bits/stdc++.h>
using namespace std;

#include "./ISplitStrategy.h"
#include "../enums/SplitType.h"

class SplitStrategyFactory {
   public:
   static shared_ptr<ISplitStrategy>getStrategy(SplitType type){
    switch(type){
        case SplitType::EQUAL:
            return make_shared<EqualSplitStrategy>();
        case SplitType::EXACT:
            return make_shared<ExactSplitStrategy>();
        case SplitType::PERCENT:
            return make_shared<PercentSplitStrategy>();
        default:
            throw invalid_argument("Invalid split type");
    }
   }
};