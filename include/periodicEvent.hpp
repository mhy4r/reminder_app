#ifndef PERIODIC_EVENT_HPP
#define PERIODIC_EVENT_HPP

#include "calendarObject.hpp"
#include "event.hpp"
#include "date.hpp"

class Pevent : public Event
{
    public:
        Pevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date);
        virtual bool is_on_day(Date date) = 0;
        Date get_finish_date() {return finish_date_;}
        Mode what() {return Mode::periodic_event;}
    protected:
        Date finish_date_;
    private:
};

class PDevent : public Pevent
{
    public:
        PDevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date);
        bool is_on_day(Date date) override;
    private:
};

class PWevent : public Pevent
{
    public:
        PWevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, std::vector<WeekDays> repeat_pattern);
        bool is_on_day(Date date) override;
    private:
        std::vector<WeekDays> repeated_days_;
};

class PMevent : public Pevent
{
    public:
        PMevent(int id, std::string title, std::string description, int start_time, int duration, Date s_date, Date f_date, int repeated_day);
        bool is_on_day(Date date) override;
    private:
        int repeated_day_;
};

#endif //PERIODIC_EVENT_HPP