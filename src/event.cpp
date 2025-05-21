#include "event.hpp"

Event::Event(int id, std::string title, std::string description, int start_time, int duration)
: id_(id)
{
    if (duration <= 0 || start_time < 0 || start_time > 23) {
        throw Status::bad_request();
    }
    title_ = title;
    description_ = description;;
    start_time_ = start_time;
    duration_ = duration;
}
