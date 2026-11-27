#include <iostream>
#include "Income.h"
#include "Expense.h"

int main() {
    // begin test

    // create one transaction of each type
    Income paycheck("Paycheck", 140.85);
    Expense groceries("Groceries", 129.37);

    // print label, description, and signed amount for each
    std::cout << paycheck.getTypeLabel() << ": " << paycheck.getDescription()
              << " " << paycheck.getSignedAmount() << std::endl;
    std::cout << groceries.getTypeLabel() << ": " << groceries.getDescription()
              << " " << groceries.getSignedAmount() << std::endl;

    // end test

    return 0;
}