#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <memory>
#include <string>
#include <vector>
#include "Transaction.h"

// the outcome of loading a file: entries loaded and lines that could not be loaded
struct LoadResult {
    int loaded;
    int skipped;
};

// a single bank account: owns every transaction recorded in it
class Account {
    public:
        // adding transactions; each is stored in date order
        void addIncome(const std::string& description, double amount, const Date& date);
        void addExpense(const std::string& description, double amount, const Date& date);

        // display
        void printTransactions() const;
        void printSummary() const;

        // saving
        void saveToFile(const std::string& filename) const;

        // loading
        LoadResult loadFromFile(const std::string& filename);

    private:
        // each unique_ptr frees its transaction automatically when the Account is destroyed
        std::vector<std::unique_ptr<Transaction>> transactions;
};

#endif