#include "system.hpp"

System::System()
{
    cmd_map_[Method::GET] = std::make_unique<Get>(*this);
    cmd_map_[Method::POST] = std::make_unique<Post>(*this);
    cmd_map_[Method::PUT] = std::make_unique<Put>(*this);
    cmd_map_[Method::DELETE] = std::make_unique<Delete>(*this);
    jev_id = 0;
}

void System::read_csv(const std::string& data)
{
    std::ifstream csv(data);
    std::string line;
    std::getline(csv, line);

    while (std::getline(csv, line)) {
        std::vector<std::string> tokens = split_with_delim(line, ',');
        holidays_.push_back(std::make_shared<Date>(tokens[0], tokens[1], tokens[2]));
    }
}

void System::handle_new_event(std::string date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt)
{
    should_be_loggedin();
    Date the_date(date);
    logged_in_->create_event(the_date, Time(std::stoi(s_time)), std::stoi(dur), title, description, is_holiday(the_date), given_opt);
}

void System::handle_new_task(std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt)
{
    should_be_loggedin();
    Date the_date(date);
    logged_in_->create_task(the_date, Time(std::stoi(time)), title, description, given_opt);
}

void System::handle_delete_task(std::string id)
{
    should_be_loggedin();
    logged_in_->delete_task(std::stoi(id));
}

void System::handle_edit_task(std::string id, std::string date, std::string time, std::string title, std::string description, std::vector<bool> given_opt)
{
    should_be_loggedin();
    logged_in_->edit_task(std::stoi(id), date, time, title, description, given_opt);
}

void System::handle_new_PDevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::vector<bool> given_opt)
{
    should_be_loggedin();
    Date start(s_date), finish(f_date);
    logged_in_->create_PDevent(start, finish, Time(std::stoi(s_time)), std::stoi(dur), title, description, get_holidays_between(start, finish), given_opt);
}

void System::handle_new_PWevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string week_days, std::vector<bool> given_opt)
{
    should_be_loggedin();
    Date start(s_date), finish(f_date);
    logged_in_->create_PWevent(start, finish, Time(std::stoi(s_time)), std::stoi(dur), title, description, get_holidays_between(start, finish), weekdays_enum_convertor(split_with_delim(week_days, WEEKDAYS_DELIMITER)), given_opt);
}

void System::handle_new_PMevent(std::string s_date, std::string f_date, std::string s_time, std::string dur, std::string title, std::string description, std::string day, std::vector<bool> given_opt)
{
    should_be_loggedin();
    Date start(s_date), finish(f_date);
    logged_in_->create_PMevent(start, finish, Time(std::stoi(s_time)), std::stoi(dur), title, description, get_holidays_between(start, finish), std::stoi(day), given_opt);
}

void System::handle_new_Jevent(std::string guests, std::string date, std::string s_time, std::string f_time, std::string title, std::string description, std::vector<bool> given_opt)
{
    should_be_loggedin();
    Date the_date(date);
    auto guests_vector = split_with_delim(guests, GUESTS_DELIMITER);
    std::for_each(guests_vector.begin(), guests_vector.end(), [&] (std::string& s) {
        s = quotationize_string(s); });
    validate_users(guests_vector);
    logged_in_->create_Jevent(jev_id + 1, guests_vector, the_date, Time(std::stoi(s_time)), Time(std::stoi(f_time)), title, description, logged_in_->get_username(), is_holiday(the_date), given_opt);
    sent_invite_to_users(guests_vector);
    ++jev_id;
}

void System::report(std::string s_date, std::string f_date, std::string mode, std::vector<bool> given_opt)
{
    should_be_loggedin();
    logged_in_->report(s_date, Date(f_date), mode, given_opt);
}

void System::see_invitations()
{
    should_be_loggedin();
    logged_in_->see_invitations();
}

void System::confirm_invitation(std::string id)
{
    should_be_loggedin();
    logged_in_->confirm_invitation(std::stoi(id));
    std::string hostname = logged_in_->get_hostname_by_id(std::stoi(id));
    auto it = find_by_username(hostname);
    (*it)->check_finalize_Jevent(std::stoi(id));
}

void System::reject_invitation(std::string id)
{
    should_be_loggedin();
    logged_in_->reject_invitation(std::stoi(id));
}

void System::validate_users(std::vector<std::string> users)
{
    if (users.empty())  throw Status::bad_request();
    for (auto& username : users) {
        if (find_by_username(username) == users_.end())  throw Status::not_found();
    }
}

void System::sent_invite_to_users(std::vector<std::string> users)
{
    auto ev = logged_in_->get_last_in_queue();
    for (auto& name : users) {
        auto it = find_by_username(name);
        (*it)->push_invitation(ev);
    }
}

void System::should_be_loggedin()
{
    if (logged_in_ == nullptr) {
        throw Status::permission_denied();
    }
}

void System::not_should_be_loggedin()
{
    if (logged_in_ != nullptr) {
        throw Status::permission_denied();
    }
}

std::vector<std::shared_ptr<User>>::iterator System::find_by_username(std::string username)
{
    return std::find_if(users_.begin(), users_.end(), [&] (std::shared_ptr<User> u) {
            return u->get_username() == username; });
}

bool System::is_dup_username(std::string username)
{
    auto it = find_by_username(username);
    if (it == users_.end()) return false;
    return true;
}

void System::sign_up(std::string username, std::string password)
{
    not_should_be_loggedin();
    if (is_dup_username(username)) {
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
    not_should_be_loggedin();
    auto user_it = find_by_username(username);

    if (user_it == users_.end())
        throw Status::not_found();
    
    else if (!(*user_it)->is_password(password))
        throw Status::permission_denied();
    else
        logged_in_ = *user_it;
}

void System::logout()
{
    should_be_loggedin();
    logged_in_ = nullptr;
}

void System::command_handler(std::vector<std::string> tokens)
{
    if (!tokens.empty()) {
        auto method = tokens[0];
        auto it = cmd_map_.find(method);
        std::vector<std::string> rest(tokens.begin() + 1, tokens.end());

        if (it != cmd_map_.end())
            it->second->execute(rest);
        else 
            throw Status::bad_request();
    }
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
            print_msg(std::cout, ex.what());
        }
    }
}

bool System::is_holiday(Date &date)
{
    if (std::find_if(holidays_.begin(), holidays_.end(), [&] (std::shared_ptr<Date> d) {
        return *d == date; }) == holidays_.end())   return false;
    return true;
}

std::vector<std::shared_ptr<Date>> System::get_holidays_between(Date d1, Date d2)
{
    std::vector<std::shared_ptr<Date>> out;
    for (auto& d : holidays_) {
        if (d1 <= *d && *d <= d2)
            out.push_back(d);
    }
    return out;
}
