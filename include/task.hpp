#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include "exception.hpp"

class Task {
    public:
        Task(int id, std::string title, std::string description, int time);
        int get_id() {return id_;}
    private:
        int id_;
        std::string title_;
        std::string description_;
        int time_;
};






#endif //TASK_HPP