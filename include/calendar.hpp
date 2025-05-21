#ifndef CALENDAR_HPP
#define CALENDAR_HPP

#include <string>
#include <map>
#include <memory>
#include <vector>
#include "date.hpp"
#include "event.hpp"

class Calendar {
    public:
        // Calendar() {}
        void add_new_event(Date date, std::shared_ptr<Event> event, bool is_holiday);
    private:
        bool over_lap_check(Date date, std::shared_ptr<Event> event);
        std::map<Date, std::vector<std::shared_ptr<Event>>> data_;
};

#endif //CALENDAR_HPP