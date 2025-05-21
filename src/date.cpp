#include "date.hpp"

int days_between(const Date& d1, const Date& d2)
{
    return 1 + std::abs(360 * (d1.get_year() - d2.get_year()) + 30 * (d1.get_month() - d2.get_month()) + d1.get_day() - d2.get_day());
}

bool is_valid(int day, int month, int year)
{
    return day > 0 && day < 31 && month > 0 && month < 13 && year >= 0;
}

Date::Date(std::string date)
{
    std::istringstream iss(date);
    int day, month, year;
    char sep1, sep2;

    if (!(iss >> day >> sep1 >> month >> sep2 >> year) || sep1 != '/' || sep2 != '/' || !is_valid(day, month, year)) {
        throw Status::bad_request();
    }
    Date(day, month, year);
}

bool Date::operator<(const Date &d) const
{
    if (d.year_ > year_) return true;
    if (d.month_ > month_) return true;
    if (d.day_ > day_) return true;
    return false;
}

bool Date::operator==(const Date& a) {
    return (a.year_ == year_) && (a.month_ == month_) && (a.day_ == day_);
}
