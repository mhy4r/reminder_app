#include "calendar.hpp"

void Calendar::add_new_event(Date date, std::shared_ptr<Event> event, bool is_holiday)
{
    if (over_lap_check(date, event)) {
        throw Status::over_lap();
    }
    if (is_holiday) {
        throw Status::holiday_error();
    }
    data_[date].events_.push_back(event);
}

void Calendar::add_new_PDevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>> &holidays)
{
    while (s_date <= f_date) {
        bool is_holiday = std::find_if(holidays.begin(), holidays.end(), [&] (std::shared_ptr<Date> d) {
        return *d == s_date;}) != holidays.end();
        add_new_event(s_date, event, is_holiday);
        ++s_date;
    }
}

void Calendar::add_new_PWevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>> &holidays, const std::vector<WeekDays> &week_days)
{
    for (auto& day : week_days) {
        Date date = s_date;
        while (date.what_day() != day) {
            // could be better
            ++date;
        }
        while (date <= f_date) {
            bool is_holiday = std::find_if(holidays.begin(), holidays.end(), [&] (std::shared_ptr<Date> d) {
            return *d == date;}) != holidays.end();
            add_new_event(date, event, is_holiday);
            date.add_days(7);
        }
    }
}

void Calendar::add_new_PMevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>> &holidays, int day)
{
    while (s_date.get_day() != day) {
        // absolute need to be changed and optimized
        ++s_date;
    }
    while (s_date <= f_date) {
        bool is_holiday = std::find_if(holidays.begin(), holidays.end(), [&] (std::shared_ptr<Date> d) {
            return *d == s_date;}) != holidays.end();
        add_new_event(s_date, event, is_holiday);
        s_date.add_days(30);
    }
}

void Calendar::add_new_task(Date date, std::shared_ptr<Task> task)
{
    data_[date].tasks_.push_back(task);
}

void Calendar::delete_task(int id)
{
    for (auto& [date, vecs] : data_) {
        std::vector<std::shared_ptr<Task>>& tasks = vecs.tasks_;
        auto it = std::find_if(tasks.begin(), tasks.end(), [&] (std::shared_ptr<Task> ts) {
            return ts->get_id() == id;});
        if (it != tasks.end()) {
            tasks.erase(it);
            return;
        }
    }
    throw Status::not_found();
}

bool Calendar::over_lap_check(Date date, std::shared_ptr<Event> event)
// instead of event pass the hour bound
{
    auto& events_this_day = data_[date].events_;
    int s_time = event->get_interval().first, f_time = event->get_interval().second;
    for (auto ev : events_this_day) {
        auto interval = ev->get_interval();
        if ((s_time < interval.second) && (f_time > interval.first)) {
            return true;
        }
    }
    return false;
}
