#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include "exception.hpp"
#include "calendarObject.hpp"

class Task : public Calendar_object
{
    public:
        Task(int id, std::string title, std::string description, Time time, Date date, std::vector<bool> given_opt);
        Mode what() const override {return Mode::task;}
        bool is_on_day(Date date) override {return date == date_;}
        void report_on(Date date) override;
};

#endif //TASK_HPP