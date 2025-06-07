#include "task.hpp"

Task::Task(int id, std::string title, std::string description, Time time, Date date, std::vector<bool> given_opt)
: Calendar_object(id, title, description, date, date, time, given_opt)
{
    step_ = 1;
}

void Task::report_on(Date date)
{
    base_report(date, Mode_conv.to_string(what()), "at " + std::to_string(time_.hour), "");
}
