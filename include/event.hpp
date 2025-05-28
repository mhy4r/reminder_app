#ifndef EVENT_HPP
#define EVENT_HPP

#include <string>
#include "exception.hpp"
#include "calendarObject.hpp"

class Event : public Cln_obj
{
    public:
        Event(int id, std::string title, std::string description, int start_time, int duration, Date date);
        std::pair<int,int> get_interval() {return {start_time_, start_time_ + duration_};}
        Mode what() {return Mode::event;}
    private:
        int start_time_;
        int duration_;
};

#endif //EVENT_HPP