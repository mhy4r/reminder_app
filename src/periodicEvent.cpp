#include "periodicEvent.hpp"

Pevent::Pevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt)
: Event(id, title, description, start_time, duration, s_date, given_opt), holys_(holidays)
{
    finish_date_ = f_date;
}

PDevent::PDevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt)
: Pevent(id, title, description, start_time, duration, s_date, f_date, holidays, given_opt)
{
    step_ = 1;
}

PWevent::PWevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, std::vector<WeekDays> repeat_pattern, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt)
: Pevent(id, title, description, start_time, duration, s_date, f_date, holidays, given_opt), repeated_days_(repeat_pattern)
{
    step_ = 7;
}

PMevent::PMevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, int repeated_day, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt)
: Pevent(id, title, description, start_time, duration, s_date, f_date, holidays, given_opt), repeated_day_(repeated_day)
{
    step_ = 30;
}

bool PDevent::is_on_day(Date date)
{
    if (date <= finish_date_ && date_ <= date && !is_holiday(date))
        return true;
    return false;
}

bool PWevent::is_on_day(Date date)
{
    if (date <= finish_date_ && date_ <= date && !is_holiday(date)) {
        for (auto& day : repeated_days_) {
            if (date.what_day() == day) 
                return true;
        }
    }
    return false;
}

bool PMevent::is_on_day(Date date)
{
    if ((date <= finish_date_ && date_ <= date) && (date.get_day() == repeated_day_) && !is_holiday(date)) {
            return true;
    }
    return false;
}

void Pevent::report_on(Date date)
{
    std::string desc = (given_opt_[0]) ? description_ : "";
    std::string typee;
    switch (step_) {
        case 1: 
            typee = "Daily";
            break;
        case 7: 
            typee = "Weekly";
            break;
        case 30: 
            typee = "Monthly";
            break;
        default:    break;
    }
    std::cout << Mode_conv.to_string(what()) << " " << title_ << " on " << date.print_date() << " from " << get_start_hour()
    << " for " << duration_ << " hours " << typee << ": " << desc<< std::endl;
}

bool Pevent::is_holiday(Date date)
{
    auto it = std::find_if(holys_.begin(), holys_.end(), [&] (std::shared_ptr<Date> d) {
        return *d == date;
    });
    return it != holys_.end();
}
