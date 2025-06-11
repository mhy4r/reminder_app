#ifndef CALENDAR_HPP
#define CALENDAR_HPP

#include <algorithm>
#include <string>
#include <memory>
#include <vector>
#include <map>
#include "date.hpp"
#include "event.hpp"
#include "joinEvent.hpp"
#include "periodicEvent.hpp"
#include "task.hpp"

class Calendar {
    public:
        int jesize() {return jevents_.size();}
        void add_new_event(std::shared_ptr<Event> event, bool is_holiday);
        void add_new_PDevent(std::shared_ptr<PDevent> event, bool holiday_exist);
        void add_new_PWevent(std::shared_ptr<PWevent> event, const std::vector<WeekDays>& holidays, const std::vector<WeekDays> &week_days);
        void add_new_PMevent(std::shared_ptr<PMevent> event, const std::vector<int>& holidays, int day);
        void add_new_Jevent_queue(std::shared_ptr<Jevent> event, bool is_holiday);
        void add_confirmed_Jevent(std::shared_ptr<Jevent> event);
        void add_new_task(std::shared_ptr<Task> task);
        void delete_task(int id);
        void edit_task(int id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt);
        void report(std::string s_date, Date f_date, std::string mode, std::vector<bool> given_opt);
        void see_invitations();
        void push_invitation(std::shared_ptr<Jevent> event) {invitations_.push_back(event);}
        void handle_invitation_decision(int id, bool accepted);
        void check_finalize_Jevent(int id);
        std::string get_hostname_by_id(int id);
        std::shared_ptr<Jevent> get_last_in_queue() {return queue_.back();}
        std::vector<std::shared_ptr<Jevent>> get_invitations() {return invitations_;}
    private:
        template<typename T> typename std::vector<std::shared_ptr<T>>::iterator find_entity_by_id(int id, std::vector<std::shared_ptr<T>>& vec);
        void sort(std::vector<std::shared_ptr<Calendar_object>>& todo);
        void dispatch(Date date, std::vector<std::shared_ptr<Calendar_object>>& todo);
        void gather_occurence_between(Date d1, Date d2, std::shared_ptr<Calendar_object> obj, std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> &temp);
        template<typename T> void gather_occurence_all_between(Date d1, Date d2, std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> &temp, std::vector<std::shared_ptr<T>>& vec, Mode mode);
        void report_preprocess(Date d1, Date d2, std::map<Date, std::vector<std::shared_ptr<Calendar_object>>> &temp, Mode mode);
        template<typename T> bool over_lap_check(Date date, std::pair<int,int> interval, std::vector<std::shared_ptr<T>>& vec);
        bool over_lap_check_events(Date date, std::pair<int,int> interval);
        bool over_lap_check_between(Date date, Date f_date, std::pair<int, int> interval, int step);

        std::vector<std::shared_ptr<Task>> tasks_;
        std::vector<std::shared_ptr<Event>> events_;
        std::vector<std::shared_ptr<Pevent>> pevents_;
        std::vector<std::shared_ptr<Jevent>> jevents_;
        std::vector<std::shared_ptr<Jevent>> queue_;
        std::vector<std::shared_ptr<Jevent>> invitations_;
};

inline int mode_priority(Mode m);

#endif //CALENDAR_HPP