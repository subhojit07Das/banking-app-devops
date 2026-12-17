#pragma once
#include <string>
#include <vector>
#include <ctime>

enum class Status { SUCCESS, FAILED, DECLINED };
enum class Type { DEPOSIT, WITHDRAWAL };

class BankAccount {
public:
    struct Transaction {
        Type type;
        double amount;
        double balanceAfter;
        Status status;
        std::string reason;
        std::time_t timestamp;
    };

    const std::vector<Transaction>& getTransactions() const;

private:
    int accountId;
    long accountNumber;
    std::string accountHolder;
    double balance;
    std::time_t createdAt;
    std::string pin;
    bool pinSet = false;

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
    std::string getAccountHolder() const;
    bool hasPin() const;
    bool setPin(const std::string& newPin);
    bool checkPin(const std::string& attempt) const;
};
