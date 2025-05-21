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

void System::handle_new_event(std::string date, std::string s_time, std::string dur, std::string title, std::string description)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date the_date = date;
    logged_in_->create_event(the_date, std::stoi(s_time), std::stoi(dur), title, description, is_holiday(the_date));
    print_msg(Response::OK);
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
        throw Status::permission_denied();
    }
    else if (is_dup_username(username)) {
        throw Status::bad_request();
    }
    else {
        users_.push_back(std::make_shared<User>(username, password));
        print_msg(Response::OK);
    }
}

void System::log_in(std::string username, std::string password)
{
    if (logged_in_ != nullptr) {
        throw Status::permission_denied();
    }
    else {
        auto user_it = std::find_if(users_.begin(), users_.end(), [&] (std::shared_ptr<User> a) {
            return a->get_username() == username;});
        if (user_it == users_.end()) {
            throw Status::not_found();
        }
        else if (!(*user_it)->is_password(password)) {
            throw Status::permission_denied();
        }
        else {
            logged_in_ = *user_it;
            print_msg(Response::OK);
        }
    }
}

void System::logout()
{
    if (logged_in_ != nullptr) {
        logged_in_ = nullptr;
        print_msg(Response::OK);
    }
    else {
        throw Status::permission_denied();
    }
}

void System::run()
{
    // error handling and translation will be done here
    // + calling command handler
}

bool System::is_holiday(Date &date)
{
    if (std::find(holidays_.begin(), holidays_.end(), date) == holidays_.end())
        return false;
    return true;
}
