#include "calendar.hpp"

void Calendar::add_new_event(std::shared_ptr<Event> event, bool is_holiday)
{
    Date date = event->get_date();
    auto interval = event->get_interval();
    if (over_lap_check_between(date, date, interval, event->get_step())) {
        throw Status::over_lap();
    }
    if (is_holiday) {
        throw Status::holiday_error();
    }
    events_.push_back(event);
}

void Calendar::add_new_PDevent(std::shared_ptr<PDevent> event, bool holiday_exist)
{
    Date s_date = event->get_date(), f_date = event->get_finish_date();
    auto interval = event->get_interval();
    if (over_lap_check_between(s_date, f_date, interval, 1))    
        throw Status::over_lap();
    pevents_.push_back(event);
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
            if(offset < 0) offset += event->get_step();
            date.add_days(offset);
        }
        if (over_lap_check_between(date, f_date, interval, 1))   
            throw Status::over_lap();
        if (std::find(holidays.begin(), holidays.end(), day) != holidays.end())
            holiday_caught = true;
    }
    pevents_.push_back(event);
    if (holiday_caught)
        throw Status::holiday_error();
}

void Calendar::add_new_PMevent(std::shared_ptr<PMevent> event, const std::vector<int> &holidays, int day)
{
    bool holiday_caught = false;
    Date date = event->get_date(), f_date = event->get_finish_date();
    int offset = day - date.get_day();
    if (offset != 0) {
        if(offset < 0) offset += event->get_step();
        date.add_days(offset);
    }
    if (over_lap_check_between(date, f_date, event->get_interval(), event->get_step()))
        throw Status::over_lap();
    if (std::find(holidays.begin(), holidays.end(), day) != holidays.end())
        holiday_caught = true;
    pevents_.push_back(event);
    if (holiday_caught)
        throw Status::holiday_error();
}

void Calendar::add_new_Jevent_queue(std::shared_ptr<Jevent> event, bool is_holiday)
{
    Date date = event->get_date();
    auto interval = event->get_interval();
    if (over_lap_check_between(date, date, interval, event->get_step())) {
        throw Status::over_lap();
    }
    if (is_holiday) {
        throw Status::holiday_error();
    }
    queue_.push_back(event);
}

void Calendar::add_confirmed_Jevent(std::shared_ptr<Jevent> event)
{
    Date date = event->get_date();
    auto interval = event->get_interval();
    if (over_lap_check_between(date, date, interval, event->get_step())) {
        throw Status::over_lap();
    }
    event->inc_accepted();
    jevents_.push_back(event);
}

void Calendar::add_new_task(std::shared_ptr<Task> task)
{
    tasks_.push_back(task);
}

void Calendar::delete_task(int id)
{
    auto it = find_entity_by_id(id, tasks_);
    if (it != tasks_.end()) {
        tasks_.erase(it);
    }
    else
        throw Status::not_found();
}

void Calendar::edit_task(int id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt)
{
    auto it = find_entity_by_id(id, tasks_);
    if (it != tasks_.end()) {
        auto ts = *it;
        if (given_opt[1]) ts->set_date(Date(date));
        if (given_opt[2]) ts->set_time(Time(std::stoi(time)));
        if (given_opt[3]) ts->set_title(title);
        if (given_opt[0]) {
            ts->set_description(description);
            ts->update_given_opt({true});
        }
    }
    else
        throw Status::not_found();
}

void Calendar::see_invitations()
{
    if (invitations_.empty())   throw Status::empty();
    std::sort(invitations_.begin(), invitations_.end(), [&] (std::shared_ptr<Jevent> a, std::shared_ptr<Jevent> b) {
        return a->get_id() < b->get_id(); });
    for (auto& inv : invitations_)
        inv->show_invite_info();
}

void Calendar::handle_invitation_decision(int id, bool accepetd)
{
    auto it = find_entity_by_id(id, invitations_);
    if (it != invitations_.end()) {
        try {
            if (accepetd)
                add_confirmed_Jevent(*it);
            invitations_.erase(it);
        }
        catch (std::invalid_argument& ex) {
            invitations_.erase(it);
            throw;
        }
    }
    else
        throw Status::not_found();
}

void Calendar::check_finalize_Jevent(int id)
{
    auto it = find_entity_by_id(id, queue_);
    if (it != queue_.end()) {
        if ((*it)->get_num_acceptions() == 1) {
            jevents_.push_back(*it);
            queue_.erase(it);
        }
    }
}

std::string Calendar::get_hostname_by_id(int id)
{
    auto it = find_entity_by_id(id, jevents_);
    return (*it)->get_hostname();
}

void Calendar::report(std::string s_date, Date f_date, std::string mode, std::vector<bool> given_opt)
{
    Date start_date;
    Mode modee = Mode::anymode;
    if (given_opt[0]) start_date = Date(s_date);
    if (given_opt[1]) modee = Mode_conv.from_string(mode);

    std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> temp;
    report_preprocess(start_date, f_date, temp, modee);
    if (temp.empty()) throw Status::empty();

    for (auto& [date, todo] : temp) {
        sort(todo);
        dispatch(date, todo);
    }
}

template<typename T> typename std::vector<std::shared_ptr<T>>::iterator Calendar::find_entity_by_id(int id, std::vector<std::shared_ptr<T>>& vec)
{
    auto it = vec.begin();
    for (; it < vec.end(); ++it) {
        if ((*it)->get_id() == id) {
            break;
        }
    }
    return it;
}

void Calendar::sort(std::vector<std::shared_ptr<Calendar_object>> &todo)
{
    std::sort(todo.begin(), todo.end(), [&] (std::shared_ptr<Calendar_object>& a, std::shared_ptr<Calendar_object>& b) {
        int ha = a->get_start_hour();
        int hb = b->get_start_hour();
        if (ha != hb)   return ha < hb;

        int pa = mode_priority(a->what());
        int pb = mode_priority(b->what());
        if (pa != pb)   return pa < pb;

        return a->get_id() < b->get_id();
    });
}

void Calendar::dispatch(Date date, std::vector<std::shared_ptr<Calendar_object>> &todo)
{
    for (auto& obj : todo)
        obj->report_on(date);
}

void Calendar::gather_occurence_between(Date d1, Date d2, std::shared_ptr<Calendar_object> obj, std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> &temp)
{
    while (d1 <= d2) {
        if (obj->is_on_day(d1)) {
            temp[d1].push_back(obj);
        }
        d1.add_days(1);
    }
}

void Calendar::report_preprocess(Date d1, Date d2, std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> &temp, Mode mode)
{
    gather_occurence_all_between(d1, d2, temp, tasks_, mode);
    gather_occurence_all_between(d1, d2, temp, events_, mode);
    gather_occurence_all_between(d1, d2, temp, pevents_, mode);
    gather_occurence_all_between(d1, d2, temp, jevents_, mode);
}

template<typename T>
void Calendar::gather_occurence_all_between(Date d1, Date d2, std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> &temp, std::vector<std::shared_ptr<T>>& vec, Mode mode)
{
    for (auto& obj : vec) {
        if (obj->what() == mode || mode == Mode::anymode) {
            Date d = std::max(obj->get_date(), d1);
            Date last = std::min(obj->get_finish_date(), d2);
            gather_occurence_between(d, last, obj, temp);
        }
    }
}

template<typename T>
bool Calendar::over_lap_check(Date date, std::pair<int, int> event_interval, std::vector<std::shared_ptr<T>>& vec)
{
    for (auto ev : vec) {
        if (ev->is_on_day(date)) {
            auto interval = ev->get_interval();
            if ((event_interval.first < interval.second) && (event_interval.second > interval.first))
                return true;
        }
    }
    return false;
}

bool Calendar::over_lap_check_events(Date date, std::pair<int, int> interval)
{
    return over_lap_check(date, interval, events_) || over_lap_check(date, interval, pevents_) || over_lap_check(date, interval, jevents_);
}

bool Calendar::over_lap_check_between(Date date, Date f_date, std::pair<int, int> interval, int step)
{
    while (date <= f_date) {
        if(over_lap_check_events(date, interval))    
            return true;
        date.add_days(step);
    }
    return false;
}

inline int mode_priority(Mode m) {
    switch (m) {
      case Mode::join_event: return 0;
      case Mode::periodic_event: return 1;
      case Mode::event: return 2;
      case Mode::task: return 3;
      default: return 4;
    }
}