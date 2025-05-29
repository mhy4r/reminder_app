#ifndef USER_HPP
#define USER_HPP

#include <memory>
#include <string>
#include <vector>
#include "calendarObject.hpp"
#include "calendar.hpp"
#include "exception.hpp"

class User {
    public:
        User(std::string username, std::string password);
        std::string get_username() { return username_;}
        bool is_password(std::string password) { return password == password_; }
        void create_event(Date date, int s_time, int dur, std::string title, std::string description, bool is_holiday);
        void create_PDevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, bool holiday_exist);
        void create_PWevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<WeekDays>& holidays, const std::vector<WeekDays>& week_days);
        void create_PMevent(Date s_date, Date f_date, int s_time, int dur, std::string title, std::string description, const std::vector<int>& holidays, int day);
        void create_task(Date date, int time, std::string title, std::string description);
        void delete_task(int id);
        void edit_task(int id, Date date, int time, std::string title, std::string description);
        void report(Date s_date, Date f_date, Mode mode);
    private:
        int ts_id;
        int ev_id;
        int pev_id;
        std::string username_;
        std::string password_;
        Calendar calendar_;
};

#endif // USER_HPP