#include <gtest/gtest.h>
#include "account.h"

TEST(BankAccountTest, InitialBalance) {
    BankAccount acc("Alice", 1000);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 1000);
}

TEST(BankAccountTest, NegativeInitialBalanceBecomeZero) {
    BankAccount acc("Alice", -50);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 0);
}

TEST(BankAccountTest, DepositIncreasesBalance) {
    BankAccount acc("Alice", 1000);
    acc.deposit(500);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 1500);
}

TEST(BankAccountTest, WithdrawDecreasesBalance) {
    BankAccount acc("Alice", 1000);
    acc.withdraw(300);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 700);
}

TEST(BankAccountTest, WithdrawMoreThanBalanceIsDeclined) {
    BankAccount acc("Alice", 100);
    acc.withdraw(500);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
}

TEST(BankAccountTest, NegativeDepositIsRejected) {
    BankAccount acc("Alice", 100);
    acc.deposit(-50);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
}

TEST(BankAccountTest, AccountNumbersAreUnique) {
    BankAccount a("Alice", 0);
    BankAccount b("Bob", 0);
    EXPECT_NE(a.getAccountNumber(), b.getAccountNumber());
}

TEST(BankAccountTest, WithdrawExactBalanceLeavesZero) {
    BankAccount acc("Alice", 500);
    acc.withdraw(500);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 0);
}

TEST(BankAccountTest, ZeroDepositIsRejected) {
    BankAccount acc("Alice", 100);
    acc.deposit(0);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
}

TEST(BankAccountTest, WithdrawNegativeAmountIsRejected) {
    BankAccount acc("Alice", 100);
    acc.withdraw(-50);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
}


TEST(BankAccountTest, WithdrawZeroIsRejected) {
    BankAccount acc("Alice", 100);
    acc.withdraw(0);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
}

TEST(BankAccountTest, MultipleDepositsAddUp) {
    BankAccount acc("Alice", 100);
    acc.deposit(100);
    acc.deposit(100);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 300);
}

TEST(BankAccountTest, DepositThenWithdrawGivesCorrectBalance) {
    BankAccount acc("Alice", 100);
    acc.deposit(200);
    acc.withdraw(50);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 250);
}

TEST(BankAccountTest, FailedWithdrawDoesNotChangeBalance) {
    BankAccount acc("Alice", 100);
    acc.withdraw(50);
    acc.withdraw(1000);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 50);
}
