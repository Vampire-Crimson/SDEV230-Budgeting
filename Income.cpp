#include "Income.h"

// constructor - passes values to Transaction
Income::Income(const std::string& description, double amount, const Date& date)
    : Transaction(description, amount, date) {}

// income adds to the balance, so the sign is positive
double Income::getSignedAmount() const {
    return getAmount();
}

// label written to the save file so the loader knows which class to create
std::string Income::getTypeLabel() const {
    return "Income";
}