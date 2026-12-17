# Budgeting App

A console-based budgeting application written in C++. It models a single bank account: you record income and expenses with dates, view a running summary, and save and load your data from a plain text file. The app follows the traditional budgeting method of recording every transaction against a running balance.

This was built as the final project for SDEV 230 (Introduction to C++).

## Features

- Add income and expense transactions, each with a description, an amount, and a date
- Enter dates as `YYYY-MM-DD`, or press Enter to use today's date
- Transactions are kept in date order automatically, even when entered out of order
- List all transactions with their dates and signed amounts (income positive, expenses negative)
- View a summary: total income, total expenses, and balance
- Save to and load from a plain text file (`budget.txt`)
- Confirmation prompts before overwriting saved data or replacing data in memory
- Load report that shows how many entries were loaded and how many lines could not be loaded
- Input validation for menu choices, descriptions, amounts, and dates

## Requirements

- If not using  the standalone Windows executable is available on [the Releases page](https://github.com/Vampire-Crimson/SDEV230-Budgeting/releases), a C++ (C++14) compiler is required

## Compiling and Running

Compile every `.cpp` file together (do not list the `.h` files):

```
g++ -Wall main.cpp Transaction.cpp Income.cpp Expense.cpp Account.cpp Date.cpp -o budget
```

If your compiler complains about `make_unique`, add `-std=c++17` to the command.

## Using the App

Type the number of an option and press Enter. Adding a transaction asks for a description,
an amount (at least 0.01, with no more than two decimal places), and a date.

### Save file format

Each transaction is one line in `budget.txt`: the type, the amount, the date, and the description.
The description is last, so it can contain spaces.

When loading, any line that cannot be read (unknown type, invalid amount, invalid date, missing description) is skipped and counted in the load report. A missing file is reported without crashing the program.

## Architecture Overview

```
Transaction  (abstract base class)
├── Income
└── Expense

Account  owns a vector of Transaction objects
Transaction  has a Date
main.cpp  runs the menu and validates input, and calls Account
```

| File | Purpose |
|------|---------|
| `Transaction.h/.cpp` | Abstract base class. Stores a private description, amount, and date. Declares the pure virtual functions `getSignedAmount()` and `getTypeLabel()`, and a virtual destructor. |
| `Income.h/.cpp` | Derived class. Returns the amount as positive and the label `"Income"`. |
| `Expense.h/.cpp` | Derived class. Returns the amount as negative and the label `"Expense"`. |
| `Date.h/.cpp` | A calendar date. Validates that the date exists, parses `YYYY-MM-DD` text, supplies today's date, and overloads `<` so dates can be sorted. |
| `Account.h/.cpp` | Owns all transactions. Adds them in date order, prints the list and summary, and saves and loads the data file. |
| `main.cpp` | The menu loop, input validation helpers, and confirmation prompts. |

### How the pieces work together

- **Polymorphism:** Amounts are always stored as positive numbers. Each child class supplies its own sign through `getSignedAmount()`, so the code that totals or lists transactions calls the same function on every object and never checks which type it is.
- **Encapsulation:** Class data is private and exposed through accessors. `Account` keeps its transaction list private, so other code can only add or print through its public functions.
- **STL and memory management:** Transactions are stored in a `std::vector<std::unique_ptr<Transaction>>`. The smart pointers free every object automatically, so the program contains no manual `new` or `delete` and no memory leaks. `Transaction` has a virtual destructor so that deleting through a base-class pointer destroys the full `Income` or `Expense` object. Other STL features used include `std::string`, `std::istringstream`, and the file stream classes.
- **Error handling:** `Date` throws `std::invalid_argument` for dates that do not exist. `Account` throws `std::runtime_error` when a file cannot be opened or written. `main.cpp` catches these exceptions around all file operations, and the loader catches date errors line by line so one bad line does not stop the load.

## Known Limitations

- The app models one account; there is no multi-account or multi-user support.
- The save file is always named `budget.txt` and is loaded from the folder the program runs in.
- Transactions cannot be edited or deleted after they are added in the program itself.
- Dates must fall between the years 1900 and 2100.
- At the menu, pressing Enter on an empty line simply waits for input, and `3abc` is read as `3`. Amounts typed like `12abc` are read as `12`.
- "Today's date" comes from the computer's clock using the standard `<ctime>` library.
  Reference: [cppreference: std::time](https://en.cppreference.com/w/cpp/chrono/c/time).
- The precompiled release is for Windows only. Other systems should compile from source.
