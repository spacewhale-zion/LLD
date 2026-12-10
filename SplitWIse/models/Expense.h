#include<bits/stdc++.h>
using namespace std;

#include "Split.h"
#include "User.h"
#include "../enums\SplitType.h"


class Expense{
  private:
  string expenseId;
  string description;
  double totaAmount;
  shared_ptr<User> paidBy;
  SplitType splitType;
  vector<shared_ptr<Split>> splits;

  public:
    Expense(string expenseId, string description, double totaAmount, shared_ptr<User> paidBy, SplitType splitType) : expenseId(expenseId), description(description), totaAmount(totaAmount), paidBy(paidBy), splitType(splitType) {}

    string getExpenseId(){
        return expenseId;
    }
    string getDescription(){
        return description;
    }
    double getTotalAmount(){
        return totaAmount;
    }
    shared_ptr<User> getPaidBy(){
        return paidBy;
    }
    vector<shared_ptr<Split>> getSplits(){
        return splits;
    } 

};