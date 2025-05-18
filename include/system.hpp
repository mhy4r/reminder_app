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

class System {
    public:
    private:
        void read_csv(std::ifstream& csv);

        void sign_up(std::string username, std::string password);
        void log_in(std::string username, std::string password);
        void logout();


        std::vector<Date> holidays_;
        std::vector<std::shared_ptr<User>> users_;
        std::shared_ptr<User> logged_in_;
};

#endif // SYSTEM_HPP