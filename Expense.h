#ifndef EXPENSE_H
#define EXPENSE_H
#include "Transaction.h"

// child class of Transaction
// money subtracted from the total balance
class Expense : public Transaction {
    public:
        // constructor
        Expense(const std::string& description, double amount);

        // functions required by Transaction
        double getSignedAmount() const override;
        std::string getTypeLabel() const override;
};

#endif