#ifndef CALENDAR_HPP
#define CALENDAR_HPP

#include <algorithm>
#include <string>
#include <memory>
#include <vector>
#include "date.hpp"
#include "event.hpp"
#include "periodicEvent.hpp"
#include "task.hpp"

class Calendar {
    public:
        // Calendar() {}
        void add_new_event(std::shared_ptr<Event> event, bool is_holiday);
        void add_new_PDevent(std::shared_ptr<PDevent> event, bool holiday_exist);
        void add_new_PWevent(std::shared_ptr<PWevent> event, const std::vector<WeekDays>& holidays, const std::vector<WeekDays> &week_days);
        void add_new_PMevent(std::shared_ptr<PMevent> event, const std::vector<int>& holidays, int day);
        void add_new_task(std::shared_ptr<Task> task);
        void delete_task(int id);
        void report();
    private:
        bool over_lap_check(Date date, std::pair<int,int> interval);
        bool Pevent_over_lap_check(Date date, Date f_date, std::pair<int, int> interval, int step);
        std::vector<std::shared_ptr<Cln_obj>> data_;
};

#endif //CALENDAR_HPP