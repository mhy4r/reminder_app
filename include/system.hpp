#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include "user.hpp"
#include "date.hpp"
#include "constants.hpp"
#include "calendar.hpp"
#include "exception.hpp"

class System {
    public:
    private:
        void read_csv(std::ifstream& csv);
        void handle_new_event(std::string date, std::string s_time, std::string dur, std::string title, std::string description);

        bool is_dup_username(std::string username);
        void sign_up(std::string username, std::string password);
        void log_in(std::string username, std::string password);
        void logout();
        void run();

        bool is_holiday(Date& date);

        std::vector<Date> holidays_;
        std::vector<std::shared_ptr<User>> users_;
        std::shared_ptr<User> logged_in_;
};

#endif // SYSTEM_HPP