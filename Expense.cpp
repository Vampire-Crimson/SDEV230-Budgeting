#include "Expense.h"

// constructor - passes values to Transaction
Expense::Expense(const std::string& description, double amount, const Date& date)
    : Transaction(description, amount, date) {}

// expense subtracts from the balance, so the sign is negative
double Expense::getSignedAmount() const {
    return -getAmount();
}

// label written to the save file so the loader knows which class to create
std::string Expense::getTypeLabel() const {
    return "Expense";
}