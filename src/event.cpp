#include "event.hpp"

Event::Event(int id, std::string title, std::string description, int start_time, int duration, Date date)
: Cln_obj(id, title, description, date, date, start_time)
{
    if (duration <= 0) {
        throw Status::bad_request();
    }
    duration_ = duration;
    step_ = 1;
}

void Event::report_on(Date date)
{
    std::cout << Mode_conv.to_string(what()) << " " << title_ << " on " << date.print_date() << " from " << get_start_hour()
    << " for " << duration_ << " hours: " << description_ << std::endl;
}