#include "Account.h"
#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "Income.h"
#include "Expense.h"

// inserts a transaction so the list stays in date order
// transactions with the same date stay in the order they were entered
static void insertInDateOrder(std::vector<std::unique_ptr<Transaction>>& list,
                              std::unique_ptr<Transaction> transaction) {
    // find the first existing transaction dated later than the new one
    unsigned int position = list.size();
    for (unsigned int i = 0; i < list.size(); i++) {
        if (transaction->getDate() < list[i]->getDate()) {
            position = i;
            break;
        }
    }
    // the vector takes ownership of the transaction, so it is moved in
    list.insert(list.begin() + position, std::move(transaction));
}

// creates an Income object and stores a pointer to it in date order
void Account::addIncome(const std::string& description, double amount, const Date& date) {
    insertInDateOrder(transactions, std::make_unique<Income>(description, amount, date));
}

// creates an Expense object and stores a pointer to it in date order
void Account::addExpense(const std::string& description, double amount, const Date& date) {
    insertInDateOrder(transactions, std::make_unique<Expense>(description, amount, date));
}

// prints every transaction with its date and signed amount
void Account::printTransactions() const {
    if (transactions.empty()) {
        std::cout << "No transactions yet.\n";
        return;
    }

    // always show two decimal places
    std::cout << std::fixed << std::setprecision(2);
    for (unsigned int i = 0; i < transactions.size(); i++) {
        std::cout << transactions[i]->getDate().toString() << " "
                  << transactions[i]->getDescription() << " "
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

// writes every transaction to a text file, one per line: type, amount, date, description
void Account::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Could not open " + filename + " for writing.");
    }

    file << std::fixed << std::setprecision(2);
    for (unsigned int i = 0; i < transactions.size(); i++) {
        file << transactions[i]->getTypeLabel() << " "
             << transactions[i]->getAmount() << " "
             << transactions[i]->getDate().toString() << " "
             << transactions[i]->getDescription() << "\n";
    }

    // streams don't throw on their own, so check whether the writing succeeded
    if (!file) {
        throw std::runtime_error("Error while writing to " + filename + ".");
    }
}

// replaces the current transactions with those stored in a text file
// returns how many entries were loaded and how many lines were skipped
LoadResult Account::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        throw std::runtime_error("Could not open " + filename + " for reading.");
    }

    // load into a temporary vector, so the current data is only replaced once reading is done
    std::vector<std::unique_ptr<Transaction>> loaded;
    int skippedLines = 0;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue; // ignore blank lines
        }

        std::istringstream lineStream(line);
        std::string label;
        double amount = 0;
        std::string dateText;
        std::string description;

        // the first three words are the type, amount, and date; the rest of the line is the description
        if (!(lineStream >> label >> amount >> dateText)) {
            skippedLines++;
            continue;
        }
        std::getline(lineStream >> std::ws, description);

        // reject amounts under one cent and missing descriptions
        if (amount < 0.01 || description.empty()) {
            skippedLines++;
            continue;
        }

        try {
            Date date = Date::parse(dateText);

            if (label == "Income") {
                insertInDateOrder(loaded, std::make_unique<Income>(description, amount, date));
            } else if (label == "Expense") {
                insertInDateOrder(loaded, std::make_unique<Expense>(description, amount, date));
            } else {
                skippedLines++; // unknown type
            }
        } catch (const std::invalid_argument&) {
            skippedLines++; // date is badly formatted or does not exist
        }
    }

    LoadResult result;
    result.loaded = static_cast<int>(loaded.size()); // count before the vector is moved
    result.skipped = skippedLines;
    transactions = std::move(loaded);
    return result;
}