#include<bits/stdc++.h>
using namespace std;
#include "./User.h"
#include "./Expense.h"
class Group{ 
  private:
  string groupId;
  string groupName;
  vector<shared_ptr<User>>users;
  vector<shared_ptr<Expense>>expenses;
  public:
    Group(string groupId, string groupName) : groupId(groupId), groupName(groupName) {}

    void addMember(const shared_ptr<User>& user){
        if(user){
            users.push_back(user);
        }
    }

    void addExpense(const shared_ptr<Expense>& expense){
        if(expense){
            expenses.push_back(expense);
        }
    }
    string getGroupId(){
        return groupId;
    }
    string getGroupName(){
        return groupName;
    }
    vector<shared_ptr<User>> getMembers(){
        return users;
    }

};