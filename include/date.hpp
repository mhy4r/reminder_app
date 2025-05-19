#ifndef DATE_HPP
#define DATE_HPP

#include <cmath>
#include <string>

class Date {
    public:
        Date(int day, int month, int year) : day_(day), month_(month), year_(year) {}
        Date(std::string day, std::string month, std::string year) { Date(std::stoi(day), std::stoi(month), (std::stoi(year))); }
        int get_day() const { return day_;}
        int get_month() const { return month_;}
        int get_year() const { return year_;}
    private:
        int day_;
        int month_;
        int year_;
};

int days_between(const Date& d1, const Date& d2);

#endif //DATE_HPP