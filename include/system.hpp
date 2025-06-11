#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <fstream>
#include <iterator>
#include <sstream>
#include <vector>
#include "user.hpp"
#include "date.hpp"
#include "constants.hpp"
#include "calendar.hpp"
#include "exception.hpp"
#include "command.hpp"

class Command;

class System {
    public:
        System();
        friend class Report;
        friend class Delete_task;
        friend class Signup;
        friend class Login;
        friend class Logout;
        friend class Create_event;
        friend class Create_Jevent;
        friend class Create_PDevent;
        friend class Create_PWevent;
        friend class Create_PMevent;
        friend class Create_task;
        friend class Edit_task;
        friend class See_Jevent;
        friend class Confirm_Jevent;
        friend class Reject_Jevent;

        void read_csv(const std::string& data);
        void run();

        void handle_new_event(std::string date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt);
        void handle_new_PDevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt);
        void handle_new_PWevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string week_days, std::vector<bool> given_opt);
        void handle_new_PMevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string day, std::vector<bool> given_opt);
        void handle_new_Jevent(std::string guests, std::string date, std::string s_time, std::string f_time, std::string title, std::string description, std::vector<bool> given_opt);
        void handle_new_task(std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt);
        void handle_delete_task(std::string id);
        void handle_edit_task(std::string id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt);
        void report(std::string s_date, std::string f_date, std::string mode, std::vector<bool> given_opt);

        void command_handler(std::vector<std::string>);

        void see_invitations();
        void confirm_invitation(std::string id);
        void reject_invitation(std::string id);

        void validate_users(std::vector<std::string> users);
        void sent_invite_to_users(std::vector<std::string> users);
        void should_be_loggedin();
        void not_should_be_loggedin();
        std::vector<std::shared_ptr<User>>::iterator find_by_username(std::string username);
        bool is_dup_username(std::string username);
        void sign_up(std::string username, std::string password);
        void log_in(std::string username, std::string password);
        void logout();

        bool is_holiday(Date& date);
        std::vector<std::shared_ptr<Jevent>> get_invitations() {return logged_in_->get_invitations();}
    private:
        std::vector<std::shared_ptr<Date>> get_holidays_between(Date d1, Date d2);

        std::vector<std::shared_ptr<Date>> holidays_;
        std::vector<std::shared_ptr<User>> users_;
        std::shared_ptr<User> logged_in_;
        std::map<std::string, std::unique_ptr<Command>> cmd_map_;

        int jev_id;
};

#endif // SYSTEM_HPP