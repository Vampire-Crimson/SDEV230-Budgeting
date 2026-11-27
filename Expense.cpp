#include "Expense.h"

// constructor - passes values to Transaction
Expense::Expense(const std::string& description, double amount)
    : Transaction(description, amount) {}

// expense subtracts from the balance, so the sign is negative
double Expense::getSignedAmount() const {
    return -getAmount();
}

// label used when listing transactions
std::string Expense::getTypeLabel() const {
    return "Expense";
}