#include "event.hpp"

Event::Event(int id, std::string title, std::string description, int start_time, int duration, Date date)
: Cln_obj(id, title, description, date)
{
    if (duration <= 0 || start_time < 0 || start_time > 23) {
        throw Status::bad_request();
    }
    start_time_ = start_time;
    duration_ = duration;
}
