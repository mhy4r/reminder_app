#ifndef USER_HPP
#define USER_HPP

// #include <memory>
#include <string>
#include <vector>

class User {
    public:
        User(std::string username, std::string password);
        std::string get_username() { return username_;}
        bool is_password(std::string password) { return password == password_; }
    private:
        std::string username_;
        std::string password_;
        Calendar calendar_;
};

#endif // USER_HPP