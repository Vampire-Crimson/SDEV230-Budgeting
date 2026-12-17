#ifndef INCOME_H
#define INCOME_H
#include "Transaction.h"

// child class of Transaction
// money added to the total balance
class Income : public Transaction {
    public:
        // constructor
        Income(const std::string& description, double amount, const Date& date);

        // functions required by Transaction
        double getSignedAmount() const override;
        std::string getTypeLabel() const override;
};

#endif