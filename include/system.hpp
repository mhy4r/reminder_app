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
        friend class Create_PDevent;
        friend class Create_PWevent;
        friend class Create_PMevent;
        friend class Create_task;
        friend class Edit_task;

        void read_csv(const std::string& data);
        void run();
    private:
        void handle_new_event(std::string date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt);
        void handle_new_PDevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt);
        void handle_new_PWevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string week_days, std::vector<bool> given_opt);
        void handle_new_PMevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string day, std::vector<bool> given_opt);
        void handle_new_task(std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt);

        void delete_task(std::string id);
        void edit_task(std::string id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt);

        void report(std::string s_date, std::string f_date, std::string mode, std::vector<bool> given_opt);

        bool is_dup_username(std::string username);
        void sign_up(std::string username, std::string password);
        void log_in(std::string username, std::string password);
        void logout();
        void command_handler(std::vector<std::string>);
        std::vector<std::string> split_commas(const std::string& line);
        std::vector<std::string> tokenize(const std::string& line);

        bool is_holiday(Date& date);
        std::vector<std::shared_ptr<Date>> get_holidays_between(Date d1, Date d2);
        std::vector<WeekDays> get_holidays_between_mod7(Date d1, Date d2);
        std::vector<int> get_holidays_between_mod30(Date d1, Date d2);
        bool is_holiday_between(Date d1, Date d2);

        std::vector<std::shared_ptr<Date>> holidays_;
        std::vector<std::shared_ptr<User>> users_;
        std::shared_ptr<User> logged_in_;

        std::unique_ptr<Command> get_router_;
        std::unique_ptr<Command> post_router_;
        std::unique_ptr<Command> put_router_;
        std::unique_ptr<Command> delete_router_;
};

#endif // SYSTEM_HPP