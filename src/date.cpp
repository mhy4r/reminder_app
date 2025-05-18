#include "date.hpp"

int days_between(const Date& d1, const Date& d2)
{
    return 1 + std::abs(360 * (d1.get_year() - d2.get_year()) + 30 * (d1.get_month() - d2.get_month()) + d1.get_day() - d2.get_day());
}