#include "user.hpp"

User::User(std::string username, std::string password)
{
    username_ = username;
    password_ = password;
    ev_id = 0;
    pev_id = 0;
}

void User::create_event(Date date, int s_time, int dur, std::string title, std::string description, bool is_holiday)
{
    std::shared_ptr<Event> ev = std::make_shared<Event> (++ev_id, title, description, s_time, dur);
    calendar_.add_new_event(date, ev, is_holiday);
}

void User::create_PDevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays)
{
    std::shared_ptr<Event> ev = std::make_shared<Event> (++pev_id, title, description, s_time, dur);
    calendar_.add_new_PDevent(s_date, f_date, ev, holidays);
}

void User::create_PWevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>> &holidays, const std::vector<WeekDays> &week_days)
{
    std::shared_ptr<Event> ev = std::make_shared<Event> (++pev_id, title, description, s_time, dur);
    calendar_.add_new_PWevent(s_date, f_date, ev, holidays, week_days);
}
