#ifndef CALENDAR_HPP
#define CALENDAR_HPP

#include <algorithm>
#include <string>
#include <map>
#include <memory>
#include <vector>
#include "date.hpp"
#include "event.hpp"
#include "task.hpp"

struct Todo
{
    std::vector<std::shared_ptr<Event>> events_;
    std::vector<std::shared_ptr<Task>> tasks_;
};


class Calendar {
    public:
        // Calendar() {}
        void add_new_event(Date date, std::shared_ptr<Event> event, bool is_holiday);
        void add_new_PDevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>>& holidays);
        void add_new_PWevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>>& holidays, const std::vector<WeekDays> &week_days);
        void add_new_PMevent(Date s_date, Date f_date, std::shared_ptr<Event> event, const std::vector<std::shared_ptr<Date>>& holidays, int day);
        void add_new_task(Date date, std::shared_ptr<Task> task);
        void delete_task(int id);
    private:
        bool over_lap_check(Date date, std::shared_ptr<Event> event);
        std::map<Date, Todo> data_;
};

#endif //CALENDAR_HPP