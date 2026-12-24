#include<bits/stdc++.h>
#include <mutex>
using namespace std;

#include "../Strategys/StrategyFactory.h"
#include "../enums/SplitType.h"
#include "../models/User.h"
#include "../models/Group.h"
#include "../models/Split.h"
#include "../models/Expense.h"


class SplitWiseService {
    
    private:
    map<string, shared_ptr<User>> users;
    map<string, shared_ptr<Group>> groups;
    map<string, map<string, double>> balanceSheet;
    atomic<int>expenseCounter{0};
    mutex ServiceMutex;

    public:


    void registerUser(shared_ptr<User> user){
        users[user->getUserId()]=user;
    }

    void createGroup(shared_ptr<Group> group){
        groups[group->getGroupId()]=group;
    }

    Expense addExpense(string desc,double total,string paidBy,SplitType type,vector<shared_ptr<Split>> splits,string groupId=""){
        lock_guard<mutex> lock(ServiceMutex);

        if (users.find(paidBy)==users.end()){
            throw invalid_argument("User not found");
        }

        auto strategy = SplitStrategyFactory::getStrategy(type);

        if (!strategy || !strategy->validateAndCompute(total, splits)){
            throw invalid_argument("Invalid splits");
        }

        string expId="EXP" + to_string(expenseCounter++);

        auto expense= make_shared<Expense>(expId, desc, total, users[paidBy], type);

        if (!groupId.empty() && groups.find(groupId)!=groups.end()){
            groups[groupId]->addExpense(expense);
        }

        for (auto &split :splits){
            string ownerId=split->getUser()->getUserId();
            if (ownerId==paidBy){
                continue;
            }

            double owedAmount=split->getAmount();
            balanceSheet[paidBy][ownerId] += owedAmount;
            balanceSheet[ownerId][paidBy] -= owedAmount;
        }

        cout << "[Expense Added] " << desc << " (Rs. " << total
             << ") paid by " << users[paidBy]->getName() << "\n";
        return *expense;

    }

    void showUserBalance(string userId){

        if(users.find(userId)==users.end()){
            lock_guard<mutex> lock(ServiceMutex);
            throw invalid_argument("User not found");
        }

        bool hasBalances=false;
        for (const auto& [otherUserId, amount] : balanceSheet[userId]) {
            if (fabs(amount) < 1e-6) continue;
            hasBalances = true;
            if (amount > 0) {
                cout << "  " << users[otherUserId]->getName() << " owes "
                     << users[userId]->getName() << ": Rs. " << amount << "\n";
            } else {
                cout << "  " << users[userId]->getName() << " owes "
                     << users[otherUserId]->getName() << ": Rs. " << -amount << "\n";
            }
        }
        if (!hasBalances) cout << "  All settled up!\n";

       
    }
    void simplifyDebts() {
        lock_guard<mutex> lock(ServiceMutex);
        cout << "\n=== Simplified Debt Transactions ===\n";

        // 1. Compute net balance per user
        priority_queue<pair<double, string>> creditors; // Max-heap: {+netBalance, userId}
        priority_queue<pair<double, string>> debtors;   // Max-heap: {+abs(debt), userId}

        for (const auto& [userId, ledger] : balanceSheet) {
            double net = 0.0;
            for (const auto& [otherId, amt] : ledger) net += amt;
            if (net > 1e-6) creditors.push({net, userId});
            else if (net < -1e-6) debtors.push({-net, userId});
        }

        // 2. Match largest debtor with largest creditor
        while (!creditors.empty() && !debtors.empty()) {
            auto [creditAmt, creditorId] = creditors.top(); creditors.pop();
            auto [debtAmt, debtorId] = debtors.top(); debtors.pop();

            double settleAmt = min(creditAmt, debtAmt);
            cout << "  " << users[debtorId]->getName() << " pays "
                 << users[creditorId]->getName() << ": Rs. " << settleAmt << "\n";

            if (creditAmt - settleAmt > 1e-6) {
                creditors.push({creditAmt - settleAmt, creditorId});
            }
            if (debtAmt - settleAmt > 1e-6) {
                debtors.push({debtAmt - settleAmt, debtorId});
            }
        }
    }


    };
   
  
