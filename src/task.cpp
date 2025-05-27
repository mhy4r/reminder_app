#include "task.hpp"

Task::Task(int id, std::string title, std::string description, int time, Date date)
: Cln_obj(id, title, description, date)
{
    if (time < 0 || time > 23) {
        throw Status::bad_request();
    }
    time_ = time;
}