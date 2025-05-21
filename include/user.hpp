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
    private:

        int ev_id;
        std::string username_;
        std::string password_;
        Calendar calendar_;
};

#endif // USER_HPP