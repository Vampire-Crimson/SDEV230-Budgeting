#include "Account.h"
#include <iomanip>
#include <iostream>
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