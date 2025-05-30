#include "calendarObject.hpp"

const Enum_converter<Mode> Mode_conv({
    {"event", Mode::event},
    {"periodic_event", Mode::periodic_event},
    {"task", Mode::task},
});

Cln_obj::Cln_obj(int id, std::string title, std::string description, Date date, Date finish_date, int time, std::vector<bool> given_opt)
: id_(id), title_(title), description_(description), date_(date), finish_date_(finish_date), given_opt_(given_opt)
{
    if (time < 0 || time > 23) {
        throw Status::bad_request();
    }
    time_ = time;
}