#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include "exception.hpp"
#include "calendarObject.hpp"

class Task : public Cln_obj
{
    public:
        Task(int id, std::string title, std::string description, int time, Date date);
        Mode what() {return Mode::task;}
    private:
        int time_;
};






#endif //TASK_HPP