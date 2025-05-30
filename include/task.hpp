#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include "exception.hpp"
#include "calendarObject.hpp"

class Task : public Cln_obj
{
    public:
        Task(int id, std::string title, std::string description, int time, Date date, std::vector<bool> given_opt);
        Mode what() {return Mode::task;}
        bool is_on_day(Date date) override {return date == date_;}
        void report_on(Date date) override;
    private:
};

#endif //TASK_HPP