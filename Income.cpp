#include "Income.h"

// constructor - passes values to Transaction
Income::Income(const std::string& description, double amount)
    : Transaction(description, amount) {}

// income adds to the balance, so the sign is positive
double Income::getSignedAmount() const {
    return getAmount();
}

// label used when listing transactions
std::string Income::getTypeLabel() const {
    return "Income";
}