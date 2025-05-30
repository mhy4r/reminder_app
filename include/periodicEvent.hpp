#ifndef PERIODIC_EVENT_HPP
#define PERIODIC_EVENT_HPP

#include <memory>
#include "calendarObject.hpp"
#include "event.hpp"
#include "date.hpp"

class Pevent : public Event
{
    public:
        Pevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt);
        Mode what() {return Mode::periodic_event;}
        void report_on(Date date) override;
        bool is_holiday(Date date);
    protected:
        std::vector<std::shared_ptr<Date>> holys_;
};

class PDevent : public Pevent
{
    public:
        PDevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt);
        bool is_on_day(Date date) override;
    private:
};

class PWevent : public Pevent
{
    public:
        PWevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, std::vector<WeekDays> repeat_pattern, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt);
        bool is_on_day(Date date) override;
    private:
        std::vector<WeekDays> repeated_days_;
};

class PMevent : public Pevent
{
    public:
        PMevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, int repeated_day, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt);
        bool is_on_day(Date date) override;
    private:
        int repeated_day_;
};

#endif //PERIODIC_EVENT_HPP