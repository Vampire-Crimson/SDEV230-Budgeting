#include <iostream>
#include <fstream>
#include <limits>
#include <string>
#include <exception>
#include <stdexcept>
#include <cmath>
#include "Account.h"

// returns true if the text is empty or contains only spaces and tabs
bool isBlank(const std::string& text) {
    return text.find_first_not_of(" \t") == std::string::npos;
}

// returns true if the file can be opened for reading, meaning it already exists
bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

// returns true if the amount is at least one cent and has no fractions of a cent
bool isValidAmount(double amount) {
    if (amount < 0.01) {
        return false;
    }
    // doubles are slightly inexact, so allow a tiny tolerance when checking for whole cents
    double cents = amount * 100;
    return std::fabs(cents - std::round(cents)) < 0.000001;
}

// asks the user for a date; pressing Enter uses today's date
// returns false (after explaining why) if the text is not a valid date
bool readDate(Date& date) {
    std::cout << "Enter the date (YYYY-MM-DD), or press Enter for today: ";
    std::string text;
    std::getline(std::cin, text);

    if (isBlank(text)) {
        date = Date::today();
        return true;
    }

    try {
        date = Date::parse(text);
        return true;
    } catch (const std::invalid_argument& error) {
        std::cout << "Invalid date: " << error.what() << "\n";
        return false;
    }
}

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
            // if input has ended entirely, no further choice can ever be read, so exit
            if (std::cin.eof()) {
                std::cout << "\nInput ended. Exiting program...";
                break;
            }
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

                // a blank description would be skipped as damaged when the file is loaded
                if (isBlank(description)) {
                    std::cout << "Description cannot be empty. Income not added.\n";
                    break;
                }

                std::cout << "Enter the amount (for example 12.50): ";
                if (!(std::cin >> amount) || !isValidAmount(amount)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid amount. Use a number of at least 0.01 "
                              << "with no more than two decimal places. Income not added.\n";
                    break;
                }
                // discard the rest of the amount line before reading the date
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                // store exactly the cents the user meant
                amount = std::round(amount * 100) / 100;

                Date date = Date::today();
                if (!readDate(date)) {
                    std::cout << "Income not added.\n";
                    break;
                }

                account.addIncome(description, amount, date);
                std::cout << "Income added.\n";
                break;
            }

            case 2: { // user selected "Add expense"
                std::string description;
                double amount = 0;

                std::cout << "Enter a description: ";
                std::getline(std::cin, description);

                // a blank description would be skipped as damaged when the file is loaded
                if (isBlank(description)) {
                    std::cout << "Description cannot be empty. Expense not added.\n";
                    break;
                }

                std::cout << "Enter the amount (for example 12.50): ";
                if (!(std::cin >> amount) || !isValidAmount(amount)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid amount. Use a number of at least 0.01 "
                              << "with no more than two decimal places. Expense not added.\n";
                    break;
                }
                // discard the rest of the amount line before reading the date
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                // store exactly the cents the user meant
                amount = std::round(amount * 100) / 100;

                Date date = Date::today();
                if (!readDate(date)) {
                    std::cout << "Expense not added.\n";
                    break;
                }

                account.addExpense(description, amount, date);
                std::cout << "Expense added.\n";
                break;
            }

            case 3:
                account.printTransactions();
                break;

            case 4:
                account.printSummary();
                break;

            case 5: { // user selected "Save to file"
                // saving replaces the whole file, so confirm first if one already exists
                if (fileExists("budget.txt")) {
                    std::cout << "Saving will replace the data already stored in budget.txt.\n"
                              << "Continue? (Y/N): ";
                    std::string answer;
                    std::getline(std::cin, answer);

                    // anything other than y or Y cancels, so a stray keypress can't overwrite data
                    if (answer != "y" && answer != "Y") {
                        std::cout << "Save cancelled. No changes were made.\n";
                        break;
                    }
                }

                try {
                    account.saveToFile("budget.txt");
                    std::cout << "Saved to budget.txt.\n";
                } catch (const std::exception& error) {
                    std::cout << "Save failed: " << error.what() << "\n";
                }
                break;
            }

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