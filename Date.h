#ifndef DATE_H
#define DATE_H
#include <string>

// a calendar date; an invalid date is rejected with std::invalid_argument
class Date {
    public:
        // constructor: throws std::invalid_argument if the date does not exist
        Date(int year, int month, int day);

        // builds a Date from text like "2026-12-17"
        // throws std::invalid_argument if the text is badly formatted or not a real date
        static Date parse(const std::string& text);

        // returns today's date from the computer's clock
        static Date today();

        // returns the date as text, e.g. "2026-12-17"
        std::string toString() const;

        // lets dates be compared with <, so transactions can be kept in date order
        bool operator<(const Date& other) const;

    private:
        int year;
        int month;
        int day;
};

#endif