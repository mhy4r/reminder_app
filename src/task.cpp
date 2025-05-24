#include "task.hpp"

Task::Task(int id, std::string title, std::string description, int time)
: id_(id)
{
    if (time < 0 || time > 23) {
        throw Status::bad_request();
    }
    title_ = title;
    description_ = description;;
    time_ = time;
}