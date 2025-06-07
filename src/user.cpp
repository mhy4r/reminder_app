#include "user.hpp"

User::User(std::string username, std::string password)
{
    username_ = username;
    password_ = password;
    ev_id = 0;
    pev_id = 0;
    ts_id = 0;
}

void User::create_event(Date date, Time s_time, int dur, std::string title, std::string description, bool is_holiday, std::vector<bool> given_opt)
{
    std::shared_ptr<Event> ev = std::make_shared<Event> (ev_id + 1, title, description, s_time, dur, date, given_opt);
    calendar_.add_new_event(ev, is_holiday);
    ++ev_id;
}

void User::create_PDevent(Date s_date, Date f_date, Time s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt)
{
    std::shared_ptr<PDevent> ev = std::make_shared<PDevent> (pev_id + 1, title, description, s_time, dur, s_date, f_date, holidays, given_opt);
    calendar_.add_new_PDevent(ev, !holidays.empty());
    ++pev_id;
}

void User::create_PWevent(Date s_date, Date f_date, Time s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, const std::vector<WeekDays> &week_days, std::vector<bool> given_opt)
{
    std::shared_ptr<PWevent> ev = std::make_shared<PWevent> (pev_id + 1, title, description, s_time, dur, s_date, f_date, week_days, holidays, given_opt);
    calendar_.add_new_PWevent(ev, weekdays_enum_convertor(holidays), week_days);
    ++pev_id;
}

void User::create_PMevent(Date s_date, Date f_date, Time s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, int day, std::vector<bool> given_opt)
{
    std::shared_ptr<PMevent> ev = std::make_shared<PMevent> (pev_id + 1, title, description, s_time, dur, s_date, f_date, day, holidays, given_opt);
    calendar_.add_new_PMevent(ev, date_mod30_convertor(holidays), day);
    ++pev_id;
}

void User::create_Jevent(int id, std::vector<std::string> guests_vector, Date date, Time s_time, Time f_time, std::string title, std::string description, std::string host, bool is_holiday, std::vector<bool> given_opt)
{
    std::shared_ptr<Jevent> jev = std::make_shared<Jevent> (id, date, s_time, (f_time.hour - s_time.hour), title, description, guests_vector, host, given_opt);
    calendar_.add_new_Jevent_queue(jev, is_holiday);
}

void User::create_task(Date date, Time time, std::string title, std::string description, std::vector<bool> given_opt)
{
    std::shared_ptr<Task> ts = std::make_shared<Task> (ts_id + 1, title, description, time, date, given_opt);
    calendar_.add_new_task(ts);
    ++ts_id;
}

void User::delete_task(int id)
{
    if (id > ts_id) {
        throw Status::not_found();
    }
    calendar_.delete_task(id);
}

void User::edit_task(int id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt)
{
    if (id > ts_id) {
        throw Status::not_found();
    }
    bool some_changes_happened = false;
    for (auto b : given_opt)
        if (b) some_changes_happened = true;
    if (!some_changes_happened) throw Status::bad_request();
    
    calendar_.edit_task(id, date, time, title, description, given_opt);
}

void User::report(std::string s_date, Date f_date, std::string mode, std::vector<bool> given_opt)
{
    calendar_.report(s_date, f_date, mode, given_opt);
}

void User::see_invitations()
{
    calendar_.see_invitations();
}

void User::push_invitation(std::shared_ptr<Jevent> event)
{
    calendar_.push_invitation(event);
}

void User::confirm_invitation(int id)
{
    calendar_.handle_invitation_decision(id, true);
}

void User::reject_invitation(int id)
{
    calendar_.handle_invitation_decision(id, false);
}

void User::check_finalize_Jevent(int id)
{
    calendar_.check_finalize_Jevent(id);
}

std::string User::get_hostname_by_id(int id)
{
    return calendar_.get_hostname_by_id(id);
}

std::shared_ptr<Jevent> User::get_last_in_queue()
{
    return calendar_.get_last_in_queue();
}
