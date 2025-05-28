#ifndef DATE_HPP
#define DATE_HPP

#include <cmath>
#include <string>
#include <vector>
#include <sstream>
#include "exception.hpp"
#include "utils.hpp"

enum class WeekDays {
    Saturday = 0, Sunday = 1, Monday = 2, Tuesday = 3, Wednesday = 4, Thursday = 5, Friday = 6
};

static const Enum_converter<WeekDays> Weekday_conv ({
    {"Saturday", WeekDays::Saturday},
    {"Sunday", WeekDays::Sunday},
    {"Monday", WeekDays::Monday},
    {"Tuesday", WeekDays::Tuesday},
    {"Wednesday", WeekDays::Wednesday},
    {"Thursday", WeekDays::Thursday},
    {"Friday", WeekDays::Friday}
});

class Date {
    public:
        Date(int day, int month, int year) : day_(day), month_(month), year_(year) {}
        Date(std::string day, std::string month, std::string year) { Date(std::stoi(day), std::stoi(month), (std::stoi(year))); }
        Date(std::string date);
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
std::vector<WeekDays> weekdays_enum_convertor(std::vector<std::string>);

#endif //DATE_HPP