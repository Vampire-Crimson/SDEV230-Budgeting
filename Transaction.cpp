#include "Transaction.h"

// constructor
Transaction::Transaction(const std::string& description, double amount)
    : description(description), amount(amount) {}

// getter for description
std::string Transaction::getDescription() const {
    return description;
}

// getter for amount
double Transaction::getAmount() const {
    return amount;
}