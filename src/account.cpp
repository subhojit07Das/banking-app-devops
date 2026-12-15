#include "account.h"
#include <iostream>
#include <iomanip>

using namespace std;

static int generateAccountId() {
    static int currentId = 1;
    return currentId++;
}

static long generateAccountNumber() {
    static long accountNumber = 100;
    return accountNumber++;
}


static string typeToString(Type type) {
    switch (type) {
    case Type::DEPOSIT:    
        return "DEPOSIT";
    case Type::WITHDRAWAL: 
        return "WITHDRAWAL";
    }
    return "UNKNOWN";
}

static string statusToString(Status status) {
    switch (status) {
    case Status::SUCCESS:  
        return "SUCCESS";
    case Status::FAILED:   
        return "FAILED";
    case Status::DECLINED: 
        return "DECLINED";
    }
    return "UNKNOWN";
}

BankAccount::BankAccount(const string& accountHolder, double balance)
    : accountId(generateAccountId()),
      accountNumber(generateAccountNumber()),
      accountHolder(accountHolder),
      balance(balance < 0 ? 0 : balance),
      createdAt(time(nullptr)) {}

void BankAccount::record(Type type, double amount, Status status, const string& reason) {
        transactions.push_back({type, amount, balance, status, reason, time(nullptr)});
}

void BankAccount::displayTransactionDetails(const Transaction& t, size_t index) const {
            tm* localTime = localtime(&t.timestamp);
            cout << "#" << index + 1 << " | ";
            cout << typeToString(t.type) << " | ";
            cout << "Amount: " << (t.amount) << " | ";
            cout << "Balance: " << (t.balanceAfter) << " | ";
            cout << statusToString(t.status) << " | ";
            cout << t.reason << " | ";
            cout << "Date & Time: " << put_time(localTime, "%d-%m-%Y %H:%M:%S") << '\n';
    }

void BankAccount::displayDetail() const {
    cout << "Account ID: " << accountId << '\n';
    cout << "Account Number: " << accountNumber << '\n';
    cout << "Account Holder Name: " << accountHolder << '\n';
    cout << "Balance: " << (balance) << '\n';
    cout << "Account created on: " << ctime(&createdAt);
    cout << "---------- END ----------" << "\n";
}

void BankAccount::deposit(double amount) {      
    if (amount <= 0) {
        cout << "Deposit failed: amount must be greater than 0." << '\n';
        record(Type::DEPOSIT, amount, Status::FAILED, "Invalid amount");
        return;
    }
    balance += amount;
    cout << "Deposit successful. Balance: " << (balance) << '\n';
    record(Type::DEPOSIT, amount, Status::SUCCESS, "Deposit completed");
}

void BankAccount::withdraw(double amount) {
    if (amount <= 0) {
        cout << "Withdrawal failed: amount must be greater than 0." << '\n';
        record(Type::WITHDRAWAL, amount, Status::FAILED, "Invalid amount");
        return;
    }
    if (amount > balance) {
        cout << "Withdrawal declined: insufficient balance. Available: " << (balance) << '\n';
        record(Type::WITHDRAWAL, amount, Status::DECLINED, "Insufficient balance");
        return;
    }
    balance -= amount;
    cout << "Withdrawal successful. Balance: " << (balance) << '\n';
    record(Type::WITHDRAWAL, amount, Status::SUCCESS, "Withdrawal completed");
}

void BankAccount::displayTransaction() const {
    if (transactions.empty()) {
        cout << "No transactions history available.\n";
        return;
    }
    for(size_t i=0; i<transactions.size(); i++) {
        displayTransactionDetails(transactions[i], i);
    }
}

void BankAccount::displayUnsuccessfulTransactions() const {
    if (transactions.empty()) {
        cout << "No transaction history available.\n"; 
        return;
    }
    bool found = false;
    cout << "-------- List of unsuccessful transactions --------" << '\n';
    for(size_t i = 0; i < transactions.size(); i++) {
        if(transactions[i].status == Status::DECLINED ||
            transactions[i].status == Status::FAILED) {
                displayTransactionDetails(transactions[i], i);         
                found = true;
        }
    }
    if(!found) {
        cout << "No unsuccessful transactions found." << '\n';
    }
}

long BankAccount::getAccountNumber() const {
    return accountNumber;
}

double BankAccount::getBalance() const {
    return balance;
}

string BankAccount::getAccountHolder() const {
    return accountHolder;
}

const std::vector<BankAccount::Transaction>& BankAccount::getTransactions() const {
    return transactions;
}