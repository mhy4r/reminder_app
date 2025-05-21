#ifndef EVENT_HPP
#define EVENT_HPP

#include <string>
#include "exception.hpp"

class Event
{
    public:
        Event(int id, std::string title, std::string description, int start_time, int duration);
        std::pair<int,int> get_interval() {return {start_time_, start_time_ + duration_};}
    private:
        int id_;
        std::string title_;
        std::string description_;
        int start_time_;
        int duration_;
};

// class Pevent : public Event {
//     public:
//         Pevent()
//     private:
// }

#endif //EVENT_HPP