#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>
#include <string>
#include "Income.h"
#include "Expense.h"

int main() {
    std::vector<Transaction*> transactions; // holds every transaction the user adds
    int choice = -1; // used for menu navigation

    // main menu
    do {
        std::cout << "\n[1] Add income\n"
                  << "[2] Add expense\n"
                  << "[3] List all transactions\n"
                  << "[0] Quit\n"
                  << "Enter your choice (0-3): ";

        // if the user typed something that isn't a number, reset cin
        if (!(std::cin >> choice)) {
            std::cin.clear();
            choice = -1;
        }
        // throw away anything left on the line
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: { // user selected "Add income"
                std::string description;
                double amount = 0;

                std::cout << "Enter a description: ";
                std::getline(std::cin, description);

                std::cout << "Enter the amount as a positive number: ";
                if (!(std::cin >> amount) || amount <= 0) {
                    std::cin.clear();
                    std::cout << "Invalid amount. Income not added.\n";
                } else {
                    transactions.push_back(new Income(description, amount));
                    std::cout << "Income added.\n";
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }

            case 2: { // user selected "Add expense"
                std::string description;
                double amount = 0;

                std::cout << "Enter a description: ";
                std::getline(std::cin, description);

                std::cout << "Enter the amount as a positive number: ";
                if (!(std::cin >> amount) || amount <= 0) {
                    std::cin.clear();
                    std::cout << "Invalid amount. Expense not added.\n";
                } else {
                    transactions.push_back(new Expense(description, amount));
                    std::cout << "Expense added.\n";
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }

            case 3:
                if (transactions.empty()) {
                    std::cout << "No transactions yet.\n";
                } else {
                    // always show two decimal places, e.g. 50.00
                    std::cout << std::fixed << std::setprecision(2);
                    for (unsigned int i = 0; i < transactions.size(); i++) {
                        std::cout << i + 1 << ". "
                                  << transactions[i]->getTypeLabel() << ": "
                                  << transactions[i]->getDescription() << " "
                                  << transactions[i]->getSignedAmount() << "\n";
                    }
                }
                break;

            case 0:
                std::cout << "Exiting program...";
                break;

            default:
                std::cout << "Invalid choice. Please enter a number from 0 to 3.\n";
        }
    } while (choice != 0);

    // free the memory - every new needs a matching delete
    for (unsigned int i = 0; i < transactions.size(); i++) {
        delete transactions[i];
    }
    transactions.clear();

    return 0;
}
