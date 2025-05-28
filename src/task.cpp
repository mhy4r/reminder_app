#include "task.hpp"

Task::Task(int id, std::string title, std::string description, int time, Date date)
: Cln_obj(id, title, description, date, date, time)
{
    step_ = 1;
}

void Task::report_on(Date date)
{
    std::cout << Mode_conv.to_string(what()) << " " << title_ << " on " << date.print_date() << " at " << get_start_hour()
    << ": " << description_ << std::endl;
}
