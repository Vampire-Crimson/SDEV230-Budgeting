#include <iostream>
#include <vector>
#include "Income.h"
#include "Expense.h"

int main() {
    // begin test

    // vector of base-class pointers - each one points to an Income or an Expense
    std::vector<Transaction*> transactions;

    // create each object with new and store its address in the vector
    transactions.push_back(new Income("Paycheck", 140.85));
    transactions.push_back(new Expense("Groceries", 129.37));

    // print label, description, and signed amount for each
    for (unsigned int i = 0; i < transactions.size(); i++) {
        std::cout << transactions[i]->getTypeLabel() << ": "
                  << transactions[i]->getDescription() << " "
                  << transactions[i]->getSignedAmount() << std::endl;
    }

    // free the memory - every new needs a matching delete
    for (unsigned int i = 0; i < transactions.size(); i++) {
        delete transactions[i];
    }
    transactions.clear();

    // end test

    return 0;
}
