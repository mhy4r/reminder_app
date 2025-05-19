#include "system.hpp"

void System::read_csv(std::ifstream& csv)
{
    std::string line;
    std::getline(csv, line);

    while (std::getline(csv, line)) {
        std::istringstream stream(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(stream, token, ',')) {
            tokens.push_back(token);
        }
        holidays_.push_back(Date(tokens[0], tokens[1], tokens[2]));
    }
}

bool System::is_dup_username(std::string username)
{
    auto it = std::find_if(users_.begin(), users_.end(), [&] (std::shared_ptr<User> a) {
        return a->get_username() == username; });
    if (it == users_.end()) return false;
    return true;
}

void System::sign_up(std::string username, std::string password)
{
    if (logged_in_ != nullptr) {
        print_msg(Status::PERMISSION_DENIED);
    }
    else if (is_dup_username(username)) {
        print_msg(Status::BAD_REQUEST);
    }
    else {
        users_.push_back(std::make_shared<User>(username, password));
    }
}

void System::log_in(std::string username, std::string password)
{
    if (logged_in_ != nullptr) {
        print_msg(Status::PERMISSION_DENIED);
    }
    else {
        auto user_it = std::find_if(users_.begin(), users_.end(), [&] (std::shared_ptr<User> a) {
            return a->get_username() == username;});
        if (user_it == users_.end()) {
            print_msg(Status::NOT_FOUND);
        }
        else if (!(*user_it)->is_password(password)) {
            print_msg(Status::PERMISSION_DENIED);
        }
        else {
            logged_in_ = *user_it;
        }
    }
}

void System::logout()
{
    if (logged_in_ != nullptr) {
        logged_in_ = nullptr;
    }
    else {
        print_msg(Status::PERMISSION_DENIED);
    }
}