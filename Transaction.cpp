#include "Transaction.h"

// constructor
Transaction::Transaction(const std::string& description, double amount, const Date& date)
    : description(description), amount(amount), date(date) {}

// getter for description
std::string Transaction::getDescription() const {
    return description;
}

// getter for amount
double Transaction::getAmount() const {
    return amount;
}

// getter for date; returns a reference so the Date is not copied
const Date& Transaction::getDate() const {
    return date;
}