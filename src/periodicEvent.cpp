#include "periodicEvent.hpp"

Pevent::Pevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date)
: Event(id, title, description, start_time, duration), start_date_(s_date), finish_date_(f_date)
{
}

PDevent::PDevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date)
: Pevent(id, title, description, start_time, duration, s_date, f_date)
{
}

PWevent::PWevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, std::vector<WeekDays> repeat_pattern)
: Pevent(id, title, description, start_time, duration, s_date, f_date), repeated_days_(repeat_pattern)
{
}

PMevent::PMevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, int repeated_day)
: Pevent(id, title, description, start_time, duration, s_date, f_date), repeated_day_(repeated_day)
{
}

bool PDevent::is_on_day(Date date)
{
    if (date <= finish_date_ && start_date_ <= date)
        return true;
    return false;
}

bool PWevent::is_on_day(Date date)
{
    if (date <= finish_date_ && start_date_ <= date) {
        for (auto& day : repeated_days_) {
            if (date.what_day() == day) 
                return true;
        }
    }
    return false;
}

bool PMevent::is_on_day(Date date)
{
    if ((date <= finish_date_ && start_date_ <= date) && (date.get_day() == repeated_day_)) {
            return true;
    }
    return false;
}
