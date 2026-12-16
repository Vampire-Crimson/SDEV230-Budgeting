#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <memory>
#include <string>
#include <vector>
#include "Transaction.h"

// a single bank account: owns every transaction recorded in it
class Account {
    public:
        // adding transactions
        void addIncome(const std::string& description, double amount);
        void addExpense(const std::string& description, double amount);

        // display
        void printTransactions() const;
        void printSummary() const;

        // saving
        void saveToFile(const std::string& filename) const;

    private:
        // each unique_ptr frees its transaction automatically when the Account is destroyed
        std::vector<std::unique_ptr<Transaction>> transactions;
};

#endif