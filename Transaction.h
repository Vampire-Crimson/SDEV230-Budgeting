#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <string>
#include "Date.h"

// parent class for Income and Expense classes
class Transaction {
    public:
        // constructor and destructor
        Transaction(const std::string& description, double amount, const Date& date);
        virtual ~Transaction() {}

        // functions defined by Transaction
        std::string getDescription() const;
        double getAmount() const;
        const Date& getDate() const;

        // functions defined by Transaction's children
        virtual double getSignedAmount() const = 0;
        virtual std::string getTypeLabel() const = 0;

    private:
        // required variables
        std::string description;
        double amount;
        Date date;
};

#endif