#include "calendarObject.hpp"

const Enum_converter<Mode> Mode_conv({
    {EVENT, Mode::event},
    {PERIODIC_EVENT, Mode::periodic_event},
    {TASK, Mode::task},
    {JOIN_EVENT, Mode::join_event}
});

Calendar_object::Calendar_object(int id, std::string title, std::string description, Date date, Date finish_date, Time time, std::vector<bool> given_opt)
:  id_(id), time_(time), date_(date), finish_date_(finish_date), title_(title), description_(description), given_opt_(given_opt)
{}

void Calendar_object::base_report(const Date& date, const std::string& type_str, const std::string& time_str, const std::string& extra) const {
    std::string desc = given_opt_[0] ? description_ : "";
    std::ostringstream os;
    os << type_str << " " << title_ << " on " << date.print_date()
        << " " << time_str << extra << ": " << desc;
    print_msg(std::cout, os.str());
}
