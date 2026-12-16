#include <iostream>
#include <limits>
#include <string>
#include <exception>
#include "Account.h"

int main() {
    Account account; // holds every transaction the user adds
    int choice = -1; // used for menu navigation

    // main menu
    do {
        std::cout << "\n[1] Add income\n"
                  << "[2] Add expense\n"
                  << "[3] List all transactions\n"
                  << "[4] View summary\n"
                  << "[5] Save to file\n"
                  << "[6] Load from file\n"
                  << "[0] Quit\n"
                  << "Enter your choice (0-6): ";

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
                    account.addIncome(description, amount);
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
                    account.addExpense(description, amount);
                    std::cout << "Expense added.\n";
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }

            case 3:
                account.printTransactions();
                break;

            case 4:
                account.printSummary();
                break;

            case 5:
                try {
                    account.saveToFile("budget.txt");
                    std::cout << "Saved to budget.txt.\n";
                } catch (const std::exception& error) {
                    std::cout << "Save failed: " << error.what() << "\n";
                }
                break;

            case 6: { // user selected "Load from file"
                std::cout << "Loading will replace everything currently in the program. "
                          << "Any unsaved entries will be lost.\n"
                          << "Continue? (Y/N): ";
                std::string answer;
                std::getline(std::cin, answer);

                // anything other than y or Y cancels, so a stray keypress can't erase data
                if (answer != "y" && answer != "Y") {
                    std::cout << "Load cancelled. No changes were made.\n";
                    break;
                }

                try {
                    LoadResult result = account.loadFromFile("budget.txt");
                    std::cout << "Entries loaded: " << result.loaded << "\n";
                    if (result.skipped > 0) {
                        std::cout << "Entries that could not be loaded: " << result.skipped << "\n";
                    }
                } catch (const std::exception& error) {
                    std::cout << "Load failed: " << error.what() << "\n"
                              << "No changes were made.\n";
                }
                break;
            }

            case 0:
                std::cout << "\nExiting program...";
                break;

            default:
                std::cout << "Invalid choice. Please enter a number from 0 to 6.\n";
        }
    } while (choice != 0);

    return 0;
}