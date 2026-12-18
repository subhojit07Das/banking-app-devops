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

TEST(BankAccountTest, InitialBalanceZeroIsAllowed) {
    BankAccount acc("Alice", 0);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 0);
}

TEST(BankAccountTest, AccountNumbersAreInOrder) {
    BankAccount a("Alice", 100);
    BankAccount b("Bob", 4500);
    EXPECT_GT(b.getAccountNumber(), a.getAccountNumber());
}

TEST(BankAccountTest, AccountHolderNameIsStored) {
    BankAccount acc("Alice", 100);
    EXPECT_EQ(acc.getAccountHolder(), "Alice");
}

TEST(BankAccountTest, NewAccountHasEmptyHistory) {
    BankAccount acc("Alice", 1000);
    EXPECT_EQ(acc.getTransactions().size(), 0u);
}

TEST(BankAccountTest, SuccessfulDepositIsRecordedInHistory) {
    BankAccount acc("Alice", 100);
    acc.deposit(1000);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::DEPOSIT);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::SUCCESS);
}

TEST(BankAccountTest, SuccessfulWithdrawalIsRecordedInHistory) {
    BankAccount acc("Alice", 100);
    acc.withdraw(50);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::WITHDRAWAL);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::SUCCESS);
}

TEST(BankAccountTest, DeclinedWithdrawalIsRecordedAsUnsuccessful) {
    BankAccount acc("Alice", 100);
    acc.withdraw(200);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::WITHDRAWAL);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::DECLINED);
}

TEST(BankAccountTest, RejectedDepositIsRecordedAsUnsuccessful) {
    BankAccount acc("Alice", 100);
    acc.deposit(-100);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::DEPOSIT);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::FAILED);
}

TEST(BankAccountTest, HistoryKeepsTransactionsInOrder) {
    BankAccount acc("Alice", 100);
    acc.deposit(1000);
    acc.withdraw(100);
    acc.deposit(500);
    EXPECT_EQ(acc.getTransactions().size(), 3u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::DEPOSIT);
    EXPECT_EQ(acc.getTransactions()[1].type, Type::WITHDRAWAL);
    EXPECT_EQ(acc.getTransactions()[2].type, Type::DEPOSIT);
}

TEST(BankAccountTest, HistoryRecordsBalanceAfterEachTransaction) {
    BankAccount acc("Alice", 100);
    acc.deposit(2000);
    acc.withdraw(1000);
    acc.deposit(500);
    EXPECT_EQ(acc.getTransactions().size(), 3u);
    EXPECT_DOUBLE_EQ(acc.getTransactions()[0].balanceAfter, 2100);
    EXPECT_DOUBLE_EQ(acc.getTransactions()[1].balanceAfter, 1100);
    EXPECT_DOUBLE_EQ(acc.getTransactions()[2].balanceAfter, 1600);
}

TEST(BankAccountTest, NewAccountHasNoPin) {
    BankAccount acc("Alice", 100);
    EXPECT_FALSE(acc.hasPin());
}

TEST(BankAccountTest, SetValidPinSucceeds) {
    BankAccount acc("Alice", 100);
    EXPECT_TRUE(acc.setPin("1234"));
    EXPECT_TRUE(acc.hasPin());
}

TEST(BankAccountTest, CheckPinAcceptsCorrectPinAndRejectsWrongPin) {
    BankAccount acc("Alice", 100);
    EXPECT_TRUE(acc.setPin("1234"));
    EXPECT_TRUE(acc.checkPin("1234"));
    EXPECT_FALSE(acc.checkPin("0000"));
}

TEST(BankAccountTest, CheckPinRejectsEmptyAttemptWhenNoPinSet) {
    BankAccount acc("Alice", 100);
    EXPECT_FALSE(acc.checkPin(""));
}

TEST(BankAccountTest, SetPinWithWrongLengthIsRejected) {
    BankAccount acc("Alice", 100);
    EXPECT_FALSE(acc.setPin("123456"));
    EXPECT_FALSE(acc.checkPin("123456"));
}

TEST(BankAccountTest, SetPinWithNonDigitsIsRejected) {
    BankAccount acc("Alice", 100);
    EXPECT_FALSE(acc.setPin("12a4"));
    EXPECT_FALSE(acc.checkPin("12a4"));
}

TEST(BankAccountTest, SecondSetPinIsRejectedAndOriginalPinStillWorks) {
    BankAccount acc("Alice", 100);
    EXPECT_TRUE(acc.setPin("2222"));
    EXPECT_TRUE(acc.checkPin("2222"));
    EXPECT_FALSE(acc.setPin("1111"));
    EXPECT_FALSE(acc.checkPin("1111"));
    EXPECT_TRUE(acc.checkPin("2222"));
}

TEST(BankAccountTest, DepositWithMoreThanTwoDecimalsIsRejected) {
    BankAccount acc("Alice", 100);
    acc.deposit(10.456);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::DEPOSIT);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::FAILED);
}

TEST(BankAccountTest, DepositWithTwoDecimalsIsAccepted) {
    BankAccount acc("Alice", 100);
    acc.deposit(100.45);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 200.45);
}

TEST(BankAccountTest, WithdrawWithMoreThanTwoDecimalsIsRejected) {
    BankAccount acc("Alice", 100);
    acc.withdraw(10.456);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::WITHDRAWAL);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::FAILED);
}

TEST(BankAccountTest, WithdrawDecimalCheckComesBeforeBalanceCheck) {
    BankAccount acc("Alice", 100);
    acc.withdraw(500.456);
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100);
    EXPECT_EQ(acc.getTransactions().size(), 1u);
    EXPECT_EQ(acc.getTransactions()[0].type, Type::WITHDRAWAL);
    EXPECT_EQ(acc.getTransactions()[0].status, Status::FAILED);
}
