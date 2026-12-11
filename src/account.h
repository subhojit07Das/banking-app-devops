#pragma once
#include <string>
#include <vector>
#include <ctime>

enum class Status { SUCCESS, FAILED, DECLINED };
enum class Type { DEPOSIT, WITHDRAWAL };

class BankAccount {
private:
    int accountId;
    long accountNumber;
    std::string accountHolder;
    double balance;
    std::time_t createdAt;

    struct Transaction {
        Type type;
        double amount;
        double balanceAfter;
        Status status;
        std::string reason;
        std::time_t timestamp;
    };

    std::vector<Transaction> transactions;

    void record(Type type, double amount, Status status, const std::string& reason);
    void displayTransactionDetails(const Transaction& t, std::size_t index) const;

public:
    BankAccount(const std::string& accountHolder, double balance);

    void displayDetail() const;
    void deposit(double amount);
    void withdraw(double amount);
    void displayTransaction() const;
    void displayUnsuccessfulTransactions() const;
    long getAccountNumber() const;
    double getBalance() const;
};