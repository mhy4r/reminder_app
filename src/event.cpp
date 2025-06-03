#include "event.hpp"

Event::Event(int id, std::string title, std::string description, int start_time, int duration, Date date, std::vector<bool> given_opt)
: Calendar_object(id, title, description, date, date, start_time, given_opt)
{
    if (duration <= 0) {
        throw Status::bad_request();
    }
    duration_ = duration;
    step_ = 1;
}

void Event::report_on(Date date)
{
    base_report(std::cout, date, Mode_conv.to_string(what()), "from " + std::to_string(get_start_hour()) + " for " + std::to_string(duration_) + " hours", "");
} 