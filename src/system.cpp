#include "system.hpp"

System::System()  : get_router_   (std::make_unique<Get>(*this)),
    post_router_  (std::make_unique<Post>(*this)),
    put_router_   (std::make_unique<Put>(*this)),
    delete_router_(std::make_unique<Delete>(*this))
{}

void System::read_csv(const std::string& data)
{
    std::ifstream csv(data);
    std::string line;
    std::getline(csv, line);

    while (std::getline(csv, line)) {
        std::istringstream stream(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(stream, token, ',')) {
            tokens.push_back(token);
        }
        holidays_.push_back(std::make_shared<Date>(tokens[0], tokens[1], tokens[2]));
    }
}

void System::handle_new_event(std::string date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt)
{
    // wrap these 3 lines in a function
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date the_date(date);
    logged_in_->create_event(the_date, std::stoi(s_time), std::stoi(dur), title, description, is_holiday(the_date), given_opt);
}

void System::handle_new_task(std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date the_date(date);
    logged_in_->create_task(the_date, std::stoi(time), title, description, given_opt);
}

void System::delete_task(std::string id)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    logged_in_->delete_task(std::stoi(id));
}

void System::edit_task(std::string id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    
    logged_in_->edit_task(std::stoi(id), Date(date), std::stoi(time), title, description, given_opt);
}

void System::handle_new_PDevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date start(s_date), finish(f_date);
    logged_in_->create_PDevent(start, finish, std::stoi(s_time), std::stoi(dur), title, description, is_holiday_between(start, finish), given_opt);
}

void System::handle_new_PWevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string week_days, std::vector<bool> given_opt)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date start(s_date), finish(f_date);
    logged_in_->create_PWevent(start, finish, std::stoi(s_time), std::stoi(dur), title, description, get_holidays_between_mod7(start, finish), weekdays_enum_convertor(split_commas(week_days)), given_opt);
}

void System::handle_new_PMevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string day, std::vector<bool> given_opt)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date start(s_date), finish(f_date);
    logged_in_->create_PMevent(start, finish, std::stoi(s_time), std::stoi(dur), title, description, get_holidays_between_mod30(start, finish), std::stoi(day), given_opt);
}

void System::report(std::string s_date, std::string f_date, std::string mode, std::vector<bool> given_opt)
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
    Date s;
    Mode m = Mode::anymode;
    if (!s_date.empty()) {s = Date(s_date);} 
    if (!mode.empty()) {m = Mode_conv.from_string(mode);} 
    logged_in_->report(s, Date(f_date), m, given_opt);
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
        std::shared_ptr<User> u = std::make_shared<User>(username, password);
        users_.push_back(u);
        logged_in_ = u;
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
        }
    }
}

void System::logout()
{
    if (logged_in_ != nullptr) {
        logged_in_ = nullptr;
    }
    else {
        throw Status::permission_denied();
    }
}

void System::command_handler(std::vector<std::string> tokens)
{
    if (!tokens.empty()) {
        auto method = tokens[0];
        std::vector<std::string> rest(tokens.begin() + 1, tokens.end());

        if (method == "GET")    get_router_->execute(rest);
        else if (method == "POST")  post_router_->execute(rest);
        else if (method == "PUT")   put_router_->execute(rest);
        else if (method == "DELETE")    delete_router_->execute(rest);
        else throw Status::bad_request();
        print_msg(Response::OK);
    }
}

std::vector<std::string> System::split_commas(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string token;
    while (std::getline(iss >> std::ws, token, ',')) {
        tokens.push_back(token);
    }
    return tokens;
}

std::vector<std::string> System::tokenize(const std::string& line) {
    std::istringstream iss(line);
    return {std::istream_iterator<std::string>(iss),
            std::istream_iterator<std::string>()};
}

void System::run()
{
    std::string line;
    while(std::getline(std::cin, line)) {
        auto tokens = tokenize(line);
        try {
            command_handler(tokens);
        }
        catch(std::invalid_argument& ex) {
            std::cout << ex.what() << std::endl;
        }
    }
}

bool System::is_holiday(Date &date)
{
    if (std::find_if(holidays_.begin(), holidays_.end(), [&] (std::shared_ptr<Date> d) {
        return *d == date; }) == holidays_.end())
        return false;
    return true;
}

std::vector<std::shared_ptr<Date>> System::get_holidays_between(Date d1, Date d2)
{
    std::vector<std::shared_ptr<Date>> out;
    for (auto& d : holidays_) {
        if (d1 <= *d && *d <= d2) {
            out.push_back(d);
        }
    }
    return out;
}

std::vector<WeekDays> System::get_holidays_between_mod7(Date d1, Date d2)
{
    std::vector<WeekDays> out;
    for (auto& d : holidays_) {
        if (d1 <= *d && *d <= d2) {
            auto weekday = d->what_day();
            if (std::find(out.begin(), out.end(), weekday) == out.end())
                out.push_back(weekday);
        }
    }
    return out;
}

std::vector<int> System::get_holidays_between_mod30(Date d1, Date d2)
{
    std::vector<int> out;
    for (auto& d : holidays_) {
        if (d1 <= *d && *d <= d2) {
            int day = d->get_day();
            if (std::find(out.begin(), out.end(), day) == out.end())
                out.push_back(day);
        }
    }
    return out;
}

bool System::is_holiday_between(Date d1, Date d2)
{
    for (auto& d : holidays_) {
        if (d1 <= *d && *d <= d2) {
            return true;
        }
    }
    return false;
}