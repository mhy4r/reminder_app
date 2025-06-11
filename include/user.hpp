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
        int jesize() {return calendar_.jesize();}
        User(std::string username, std::string password);
        std::string get_username() { return username_;}
        bool is_password(std::string password) { return password == password_; }
        void create_event(Date date, Time s_time, int dur, std::string title, std::string description, bool is_holiday, std::vector<bool> given_opt);
        void create_PDevent(Date s_date, Date f_date, Time s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, std::vector<bool> given_opt);
        void create_PWevent(Date s_date, Date f_date, Time s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, const std::vector<WeekDays>& week_days, std::vector<bool> given_opt);
        void create_PMevent(Date s_date, Date f_date, Time s_time, int dur, std::string title, std::string description, const std::vector<std::shared_ptr<Date>>& holidays, int day, std::vector<bool> given_opt);
        void create_Jevent(int id, std::vector<std::string> guests_vector, Date date, Time s_time, Time f_time, std::string title, std::string description, std::string host, bool is_holiday, std::vector<bool> given_opt);
        void create_task(Date date, Time time, std::string title, std::string description, std::vector<bool> given_opt);
        void delete_task(int id);
        void edit_task(int id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt);
        void report(std::string s_date, Date f_date, std::string mode, std::vector<bool> given_opt);
        void see_invitations();
        std::vector<std::shared_ptr<Jevent>> get_invitations() {return calendar_.get_invitations();}
        void push_invitation(std::shared_ptr<Jevent> event);
        void confirm_invitation(int id);
        void reject_invitation(int id);
        void check_finalize_Jevent(int id);
        std::string get_hostname_by_id(int id);
        std::shared_ptr<Jevent> get_last_in_queue();
    private:
        int ts_id;
        int ev_id;
        int pev_id;
        std::string username_;
        std::string password_;
        Calendar calendar_;
};

#endif // USER_HPP