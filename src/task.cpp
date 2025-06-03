#include "task.hpp"

Task::Task(int id, std::string title, std::string description, int time, Date date, std::vector<bool> given_opt)
: Calendar_object(id, title, description, date, date, time, given_opt)
{
    step_ = 1;
}

void Task::report_on(Date date)
{
    base_report(std::cout, date, Mode_conv.to_string(what()), "at " + std::to_string(get_start_hour()), "");
}
