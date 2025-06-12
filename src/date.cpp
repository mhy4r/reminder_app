#include "date.hpp"

const Enum_converter<WeekDays> Weekday_conv ({
    {Day_name::SAT, WeekDays::Saturday},
    {Day_name::SUN, WeekDays::Sunday},
    {Day_name::MON, WeekDays::Monday},
    {Day_name::TUE, WeekDays::Tuesday},
    {Day_name::WED, WeekDays::Wednesday},
    {Day_name::THU, WeekDays::Thursday},
    {Day_name::FRI, WeekDays::Friday}
});

int days_between(const Date& d1, const Date& d2)
{
    return 1 + std::abs(DAYS_IN_YEAR * (d1.get_year() - d2.get_year()) + DAYS_IN_MONTH * (d1.get_month() - d2.get_month()) + d1.get_day() - d2.get_day());
}

bool is_valid(int day, int month, int year)
{
    return day > 0 && day <= DAYS_IN_MONTH && month > 0 && month <= MONTHS_IN_YEAR && year >= 0;
}

std::vector<WeekDays> weekdays_enum_convertor(const std::vector<std::string>& days)
{
    if (days.empty())   throw Status::bad_request();
    std::vector<WeekDays> out;
    for (auto& d : days) {
        out.push_back(Weekday_conv.from_string(d));
    }
    return out;
}

std::vector<WeekDays> weekdays_enum_convertor(const std::vector<std::shared_ptr<Date>>& days)
{
    std::vector<WeekDays> out;
    for (auto& d : days) {
        out.push_back(d->what_day());
    }
    return out;
}

std::vector<int> date_mod30_convertor(const std::vector<std::shared_ptr<Date>>& days)
{
    std::vector<int> out;
    for (auto& d : days) {
        int day = d->get_day();
        if (std::find(out.begin(), out.end(), day) == out.end())
            out.push_back(day);
    }
    return out;
}

Date::Date(int day, int month, int year)
{
    if (!is_valid(day, month, year)) throw Status::bad_request();
    day_ = day;
    month_ = month;
    year_ = year;
}

Date::Date(std::string day, std::string month, std::string year)
: Date(std::stoi(day), std::stoi(month), std::stoi(year))
{}

Date::Date(std::string date)
{
    std::istringstream iss(date);
    int day, month, year;
    char sep1, sep2;

    if (!(iss >> year >> sep1 >> month >> sep2 >> day) || sep1 != DATE_SPLITOR || sep2 != DATE_SPLITOR || !is_valid(day, month, year)) {
        throw Status::bad_request();
    }
    day_ = day;
    month_ = month;
    year_ = year;
}

bool Date::operator<(const Date &d) const
{
    if (year_ != d.year_) return year_  < d.year_;
    if (month_ != d.month_) return month_ < d.month_;
    return day_ < d.day_;
}

bool Date::operator==(const Date& a) const {
    return (a.year_ == year_) && (a.month_ == month_) && (a.day_ == day_);
}

bool Date::operator<=(const Date &d) const
{
    if (*this < d || *this == d) return true;
    return false;
}

Date& Date::operator ++()
{
    add_days(1);
    return *this;
}

Date& Date::add_days(int n)
{
    int day = day_, month = month_, year = year_;
    day += n;
    if (day > DAYS_IN_MONTH) {
        month += day / DAYS_IN_MONTH;
        day %= DAYS_IN_MONTH;
        if (month > MONTHS_IN_YEAR) {
            year += month / MONTHS_IN_YEAR;
            month %= MONTHS_IN_YEAR;
        }
    }
    day_ = day;
    month_ = month;
    year_ = year;
    return *this;
}

WeekDays Date::what_day()
{
    return static_cast<WeekDays>((days_between(*this, DEFAULT_DATE) + DEFAULT_DATE_MOD7 - 1) % DAYS_IN_WEEK);
}

std::string Date::print_date() const
{
    std::ostringstream oss;
    oss << year_ << DATE_SPLITOR << std::setw(2) << std::setfill('0') << month_ << DATE_SPLITOR << std::setw(2) << std::setfill('0') << day_;
    return oss.str();
}
