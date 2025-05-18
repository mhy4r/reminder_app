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

void System::sign_up(std::string username, std::string password)
{
    users_.push_back(std::make_shared<User>(username, password));
}

void System::log_in(std::string username, std::string password)
{
    auto user_it = std::find_if(users_.begin(), users_.end(), [&] (std::shared_ptr<User> a) {
        return a->get_username() == username;});
    if (user_it == users_.end()) {}
    if (!(*user_it)->is_password(password)) {}
    logged_in_ = *user_it;
}

void System::logout()
{
    if (logged_in_ != nullptr) {
        logged_in_ = nullptr;
    }
    else {}
}