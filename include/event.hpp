#ifndef EVENT_HPP
#define EVENT_HPP

#include <string>

class Event
{
    public:
        Event(int id, std::string title, std::string description, int start_time, int duration) {}
    private:
        int id_;
        std::string title_;
        std::string description_;
        int start_time_;
        int duration_;
};



#endif //EVENT_HPP