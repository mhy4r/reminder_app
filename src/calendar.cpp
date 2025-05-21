#include "calendar.hpp"

void Calendar::add_new_event(Date date, std::shared_ptr<Event> event, bool is_holiday)
{
    if (over_lap_check(date, event)) {
        throw Status::over_lap();
    }
    if (is_holiday) {
        throw Status::holiday_error();
    }
    data_[date].push_back(event);
}

bool Calendar::over_lap_check(Date date, std::shared_ptr<Event> event)
{
    auto& events_this_day = data_[date];
    int s_time = event->get_interval().first, f_time = event->get_interval().second;
    for (auto ev : events_this_day) {
        auto interval = ev->get_interval();
        if ((s_time < interval.second) && (f_time > interval.first)) {
            return true;
        }
    }
    return false;
}
