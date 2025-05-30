#ifndef DATE_HPP
#define DATE_HPP

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include "exception.hpp"
#include "utils.hpp"

enum class WeekDays {
    Saturday = 0, Sunday = 1, Monday = 2, Tuesday = 3, Wednesday = 4, Thursday = 5, Friday = 6
};

extern const Enum_converter<WeekDays> Weekday_conv;


class Date {
    public:
        Date(int day, int month, int year) : day_(day), month_(month), year_(year) {}
        Date(std::string day, std::string month, std::string year);
        Date(std::string date);
        Date() : Date(1, 1, 1404){}
        bool operator < (const Date& d) const;
        bool operator <= (const Date& d) const;
        bool operator == (const Date &a) const;
        Date& operator ++();
        Date& add_days(int n);
        WeekDays what_day();
        std::string print_date();

        int get_day() const { return day_;}
        int get_month() const { return month_;}
        int get_year() const { return year_;}
    private:
        int day_;
        int month_;
        int year_;
};

const Date DEFAULT_DATE{1, 1, 1404};
int days_between(const Date& d1, const Date& d2);
bool is_valid(int day, int month, int year);
std::vector<WeekDays> weekdays_enum_convertor(const std::vector<std::string>&);
std::vector<WeekDays> weekdays_enum_convertor(const std::vector<std::shared_ptr<Date>>&);
std::vector<int> date_mod30_convertor(const std::vector<std::shared_ptr<Date>>&);

#endif //DATE_HPP