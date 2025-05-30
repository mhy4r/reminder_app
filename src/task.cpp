#include "task.hpp"

Task::Task(int id, std::string title, std::string description, int time, Date date, std::vector<bool> given_opt)
: Cln_obj(id, title, description, date, date, time, given_opt)
{
    step_ = 1;
}

void Task::report_on(Date date)
{
    std::string desc = (given_opt_[0]) ? description_ : "";
    std::cout << Mode_conv.to_string(what()) << " " << title_ << " on " << date.print_date() << " at " << get_start_hour()
    << ": " << desc << std::endl;
}
