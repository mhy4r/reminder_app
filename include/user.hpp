#ifndef USER_HPP
#define USER_HPP

#include <memory>
#include <string>
#include <vector>
#include "date.hpp"
#include "event.hpp"
#include "calendar.hpp"
#include "exception.hpp"

class User {
    public:
        User(std::string username, std::string password);
        std::string get_username() { return username_;}
        bool is_password(std::string password) { return password == password_; }
        void create_event(Date date, int s_time, int dur, std::string title, std::string description, bool is_holiday);
        void create_PDevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays);
        void create_PWevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, const std::vector<WeekDays>& week_days);
        void create_PMevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, int day);
        void create_task(Date date, int time, std::string title, std::string description);
        void delete_task(int id);
    private:

        int ts_id;
        int ev_id;
        int pev_id;
        std::string username_;
        std::string password_;
        Calendar calendar_;
};

#endif // USER_HPP