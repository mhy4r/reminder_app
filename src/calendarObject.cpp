#include "calendarObject.hpp"

const Enum_converter<Mode> Mode_conv({
    {EVENT, Mode::event},
    {PERIODIC_EVENT, Mode::periodic_event},
    {TASK, Mode::task},
});

Calendar_object::Calendar_object(int id, std::string title, std::string description, Date date, Date finish_date, int time, std::vector<bool> given_opt)
: date_(date), finish_date_(finish_date), title_(title), description_(description), given_opt_(given_opt), id_(id)
{
    if (time < 0 || time > 23)
        throw Status::bad_request();
    time_ = time;
}

void Calendar_object::base_report(std::ostream& out, const Date& date, const std::string& type_str, const std::string& time_str, const std::string& extra) const {
    std::string desc = given_opt_[0] ? description_ : "";
    out << type_str << " " << title_ << " on " << date.print_date()
        << " " << time_str << extra << ": " << desc << std::endl;
}
