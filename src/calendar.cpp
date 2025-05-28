#include "calendar.hpp"

void Calendar::add_new_event(std::shared_ptr<Event> event, bool is_holiday)
{
    if (over_lap_check(event->get_date(), event->get_interval())) {
        throw Status::over_lap();
    }
    if (is_holiday) {
        throw Status::holiday_error();
    }
    data_.push_back(event);
}

void Calendar::add_new_PDevent(std::shared_ptr<PDevent> event, bool holiday_exist)
{
    Date s_date = event->get_date(), f_date = event->get_finish_date();
    auto interval = event->get_interval();
    while (s_date <= f_date) {
        if(over_lap_check(s_date, interval))    
            throw Status::over_lap();
        ++s_date;
    }
    data_.push_back(event);
    if (holiday_exist)
        throw Status::holiday_error();
}

void Calendar::add_new_PWevent(std::shared_ptr<PWevent> event, const std::vector<WeekDays> &holidays, const std::vector<WeekDays> &week_days)
{
    bool holiday_caught = false;
    auto interval = event->get_interval();
    for (auto& day : week_days) {
        Date date = event->get_date(), f_date = event->get_finish_date();
        int offset = (int)day - (int)date.what_day();
        if (offset != 0) {
            if(offset < 0) offset += 7;
            date.add_days(offset);
        }
        if (Pevent_over_lap_check(date, f_date, interval, 7))   
            throw Status::over_lap();
        if (std::find(holidays.begin(), holidays.end(), day) != holidays.end())
            holiday_caught = true;
    }
    data_.push_back(event);
    if (holiday_caught)
        throw Status::holiday_error();
}

// a little dup code to be factored into small funcs
void Calendar::add_new_PMevent(std::shared_ptr<PMevent> event, const std::vector<int> &holidays, int day)
{
    bool holiday_caught = false;
    Date date = event->get_date(), f_date = event->get_finish_date();
    int offset = day - date.get_day();
    if (offset != 0) {
        if(offset < 0) offset += 30;
        date.add_days(offset);
    }
    if (Pevent_over_lap_check(date, f_date, event->get_interval(), 30))
        throw Status::holiday_error();
    if (std::find(holidays.begin(), holidays.end(), day) != holidays.end())
        holiday_caught = true;
    data_.push_back(event);
    if (holiday_caught)
        throw Status::holiday_error();
}

void Calendar::add_new_task(std::shared_ptr<Task> task)
{
    data_.push_back(task);
}

void Calendar::delete_task(int id)
{
    for (auto it = data_.begin(); it < data_.end(); ++it) {
        if (auto task = std::dynamic_pointer_cast<Task>(*it)) {
            if (task->get_id() == id) {
                data_.erase(it);
                return;
            }
        }
    }
    throw Status::not_found();
}

void Calendar::report()
{
    
}

bool Calendar::over_lap_check(Date date, std::pair<int,int> event_interval)
{
    for (auto obj : data_) {
        if (auto ev = std::dynamic_pointer_cast<Event>(obj)) {
            if (ev->get_date() == date) {
                auto interval = ev->get_interval();
                if ((event_interval.first < interval.second) && (event_interval.second > interval.first)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Calendar::Pevent_over_lap_check(Date date, Date f_date, std::pair<int, int> interval, int step)
{
    while (date <= f_date) {
        if(over_lap_check(date, interval))    
            return true;
        date.add_days(step);
    }
    return false;
}

