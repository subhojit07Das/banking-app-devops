#include "account.h"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <cmath>
#include <cctype>
#include <stdexcept>

using namespace std;

BankAccount* findAccount(vector<BankAccount>& accounts, long accountNumber) {
    for (BankAccount& account : accounts) {
        if (account.getAccountNumber() == accountNumber) {
            return &account;
        }
    }
    return nullptr;
}

bool emptyStringValidation(string& username) {
    while (true) {
        cout << "Enter your name: ";
        getline(cin, username);

        if (username.empty()) {
            cout << "Input cannot be empty. Try again.\n";
            continue;
        }

        if (username.length() < 3) {
            cout << "Name must contain at least 3 characters. Try again.\n";
            continue;
        }

        bool containsDigit = false;
        for (unsigned char c : username) {
            if (isdigit(c)) {
                containsDigit = true;
                break;
            }
        }

        if (containsDigit) {
            cout << "Name cannot contain digits. Try again.\n";
            continue;
        }

        return true;
    }
}

bool readAmount(double& amount) {
    string line;
    while (getline(cin, line)) {
        try {
            size_t pos;
            double value = stol(line, &pos);
            if (pos == line.size()) {
                amount = value;
                return true;
            }
        } catch (const exception&) {}
        cout << "Invalid input. Please try again.\nEnter an amount: ";
    }
    return false;
}

bool readAccountNumber(long& accountNumber) {
    string line;
    while (getline(cin, line)) {
        try {
            size_t pos;
            long value = stol(line, &pos);
            if (pos == line.size()) {
                accountNumber = value;
                return true;
            }
        } catch (const exception&) {}
        cout << "Invalid input. Please try again.\nEnter account number: ";
    }
    return false;
}

bool readPin(const string& prompt, string& pin) {
    cout << prompt;
    if (!getline(cin, pin)) {
        return false;
    }
    return true;
}

void account_transaction(BankAccount* acc) {
    while (true) {
        string choice;
        cout << " -------- Account Services -------- \n";
        cout << "1) Deposit \n2) Withdrawal \n3) Transaction History \n4) Unsuccessful Transactions \n0) Exit" << '\n';
        cout << "Please select from the above: ";
        if (!getline(cin, choice)) {
            break;
        }

        if (choice == "0") {
            cout << " -------- Exiting! -------- \n";
            return;
        }
        else if (choice == "1") {
            double amount;
            cout << "Enter an amount: ";
            if (readAmount(amount)) {
                acc->deposit(amount);
            }
            else {
                return;
            }
        }
        else if (choice == "2") {
            double amount;
            cout << "Enter an amount: ";
            if (readAmount(amount)) {
                acc->withdraw(amount);
            }
            else {
                return;
            }
        }
        else if (choice == "3") {
            cout << " -------- Transactions History -------- \n";
            acc->displayTransaction();
        }
        else if (choice == "4") {
            cout << " -------- Unsuccessful Transactions History -------- \n";
            acc->displayUnsuccessfulTransactions();
        }
        else {
            cout << "Invalid option selected. Please try again!\n";
            continue;
        }
    }
}

int main() {
	cout << " -------- Bank Management System -------- " << '\n';
    cout << fixed << setprecision(2);

    vector<BankAccount> accounts;
    while (true) {
        cout << "Welcome to XYZ Bank" << '\n';
        
        string choice;
        cout << "1) Create Account \n2) Display Account \n3) Login to Account \n4) Set PIN \n0) Exit" << '\n';
        cout << "Please select from the above: ";
        if (!getline(cin, choice)) {
            break;
        } 
        
        if (choice == "0") {
            cout << " -------- Thanks for banking -------- " << '\n';
            break;
        } 

        else if (choice == "1") {
            cout << " -------- Account Creation -------- " << '\n';
            string name;
            double amount;

            if(!emptyStringValidation(name)) {
                return 0;
            }
            cout << "Please enter an amount to deposit: ";
            if (readAmount(amount)) {
                BankAccount account(name, amount);
                accounts.push_back(account);
                account.displayDetail();
            }
            else {
                return 0;
            }

        }
        else if (choice == "2") {
            cout << " -------- Account Detail -------- " << '\n';
            if(accounts.empty()) {
                cout << "No accounts available." << '\n';
            }
            else {
                long number;
                cout << "Enter account number: ";
                if(readAccountNumber(number)) {
                    BankAccount* acc = findAccount(accounts, number);
                    if (acc) {
                        acc->displayDetail();
                    }
                    else {
                        cout << "Account not found.\n";
                    }
                } 
                else {
                    return 0;
                }
            }

        }
        else if (choice == "3") {
            cout << " -------- Account Login -------- " << '\n';
            long accountNumber;
            cout << "Enter account number: ";
            if(readAccountNumber(accountNumber)) {
                if (accounts.empty()) {
                    cout << "No accounts available." << '\n';
                }
                else {
                    BankAccount* acc = findAccount(accounts, accountNumber);
                    if (acc) {
                        if (!acc->hasPin()) {
                            cout << "No PIN set. Use option 4 to set one first." << '\n';
                        }
                        else {
                            int counter = 3;
                            while (counter > 0) {
                                string attempt;
                                if (!readPin("Enter PIN: ", attempt)) {
                                    return 0;
                                }

                                if (acc->checkPin(attempt)) {
                                    cout << "Login Successful" << '\n';
                                    account_transaction(acc);
                                    break;
                                }

                                --counter;
                                cout << "Incorrect PIN! Attempt Left: " << counter << '\n';
                                if (counter == 0) {
                                    cout << "ATM PIN tries exceeded." << '\n';
                                }
                            }
                        }
                    } 
                    else {
                        cout << "Account not found.\n";
                    }
                }
            }
            else {
                return 0;
            }
            
        }
        else if (choice == "4") {
            cout << " -------- PIN Setup -------- " << '\n';
            long accountNumber;
            cout << "Enter account number: ";
            if(readAccountNumber(accountNumber)) {
                if(accounts.empty()) {
                    cout << "No accounts available." << '\n';
                }
                else {
                    BankAccount* acc = findAccount(accounts, accountNumber);
                    if (acc) {
                        if (acc->hasPin()) {
                            cout << "PIN is already set for this account." << '\n';
                        }
                        else {
                            string firstPin, confirmPin;
                            if (!readPin("Create PIN: ", firstPin)) {
                                return 0;
                            }
                        
                            if (!readPin("Confirm PIN: ", confirmPin)) {
                                return 0;
                            }
                        
                            if (firstPin != confirmPin) {
                                cout << "PINs do not match." << '\n';
                            }
                            else {
                                acc->setPin(firstPin);
                            }
                        }
                    }
                    else {
                        cout << "Account not found.\n";
                    }
                }
            }

            else {
                return 0;
            }
        }

        else {
            cout << "Invalid option selected. Please try again!" << '\n';
            continue;
        }
    }
	
	return 0;
}
