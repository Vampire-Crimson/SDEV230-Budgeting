#include "Date.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

// returns true if the year is a leap year
static bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// returns the number of days in the given month of the given year
static int daysInMonth(int year, int month) {
    switch (month) {
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 31;
    }
}

// constructor: checks that the date exists before storing it
Date::Date(int year, int month, int day)
    : year(year), month(month), day(day) {
    // the month is checked before daysInMonth is called, so the month is always valid there
    if (year < 1900 || year > 2100 || month < 1 || month > 12 ||
        day < 1 || day > daysInMonth(year, month)) {
        throw std::invalid_argument("That is not a valid date (years 1900 to 2100).");
    }
}

// reads year, month, and day separated by dashes; anything else is rejected
Date Date::parse(const std::string& text) {
    std::istringstream stream(text);
    int year = 0;
    int month = 0;
    int day = 0;
    char firstDash = 0;
    char secondDash = 0;
    char extra = 0;

    // fails if a number is missing, a separator is not '-', or characters are left over
    if (!(stream >> year >> firstDash >> month >> secondDash >> day)
        || firstDash != '-' || secondDash != '-' || (stream >> extra)) {
        throw std::invalid_argument("Use the format YYYY-MM-DD.");
    }
    return Date(year, month, day); // the constructor checks that the date exists
}

// reads the computer's clock and converts it to the local calendar date
Date Date::today() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    return Date(local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
}

// pads with zeros so dates always look like 2026-01-05
std::string Date::toString() const {
    std::ostringstream text;
    text << std::setfill('0') << std::setw(4) << year << "-"
         << std::setw(2) << month << "-" << std::setw(2) << day;
    return text.str();
}

// compares year first, then month, then day
bool Date::operator<(const Date& other) const {
    if (year != other.year) {
        return year < other.year;
    }
    if (month != other.month) {
        return month < other.month;
    }
    return day < other.day;
}