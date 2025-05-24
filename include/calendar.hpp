#ifndef CALENDAR_HPP
#define CALENDAR_HPP

#include <algorithm>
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
        void add_new_PDevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>>& holidays);
        void add_new_PWevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>>& holidays, const std::vector<WeekDays> &week_days);
        void add_new_PMevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>>& holidays, int day);
    private:
        bool over_lap_check(Date date, std::shared_ptr<Event> event);
        std::map<Date, std::vector<std::shared_ptr<Event>>> data_;
};

#endif //CALENDAR_HPP