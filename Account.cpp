#include "Account.h"
#include <iomanip>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include "Income.h"
#include "Expense.h"

// creates an Income object and stores a pointer to it
void Account::addIncome(const std::string& description, double amount) {
    transactions.push_back(std::make_unique<Income>(description, amount));
}

// creates an Expense object and stores a pointer to it
void Account::addExpense(const std::string& description, double amount) {
    transactions.push_back(std::make_unique<Expense>(description, amount));
}

// prints every transaction, numbered, with its signed amount
void Account::printTransactions() const {
    if (transactions.empty()) {
        std::cout << "No transactions yet.\n";
        return;
    }

    // always show two decimal places
    std::cout << std::fixed << std::setprecision(2);
    for (unsigned int i = 0; i < transactions.size(); i++) {
        std::cout << transactions[i]->getDescription() << " "
                  << transactions[i]->getSignedAmount() << "\n";
    }
}

// prints total income, total expenses, and the resulting balance
void Account::printSummary() const {
    double totalIncome = 0;
    double totalExpenses = 0;

    for (unsigned int i = 0; i < transactions.size(); i++) {
        double signedAmount = transactions[i]->getSignedAmount();
        // amounts are stored as positive numbers, so the sign alone tells income from expense
        if (signedAmount > 0) {
            totalIncome += signedAmount;
        } else {
            totalExpenses += -signedAmount;
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total income:   " << totalIncome << "\n"
              << "Total expenses: " << totalExpenses << "\n"
              << "Balance:        " << totalIncome - totalExpenses << "\n";
}

// writes every transaction to a text file, one per line: type, amount, description
void Account::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Could not open " + filename + " for writing.");
    }

    file << std::fixed << std::setprecision(2);
    for (unsigned int i = 0; i < transactions.size(); i++) {
        file << transactions[i]->getTypeLabel() << " "
             << transactions[i]->getAmount() << " "
             << transactions[i]->getDescription() << "\n";
    }

    // streams don't throw on their own, so check whether the writing succeeded
    if (!file) {
        throw std::runtime_error("Error while writing to " + filename + ".");
    }
}