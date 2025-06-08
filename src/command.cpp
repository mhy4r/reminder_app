#include "command.hpp"

Command_router::Command_router(System &sys) : Command(sys) {}

void Command_router::execute(const std::vector<std::string> &tokens)
{
    auto verb = tokens.begin();
    auto func = registry_.find(*verb);
    if (func == registry_.end())    throw Status::not_found();
    if (*(tokens.begin() + 1) != QUESTION_MARK || tokens.size() % 2)   throw Status::bad_request();
    func->second()->execute({tokens.begin() + 2, tokens.end()});
}

Get::Get(System& sys) : Command_router(sys)
{
    registry_[Verb::REPORT] = [&] () {return std::make_unique<Report>(sys);};
    registry_[Verb::JOIN_EVENT] = [&] () {return std::make_unique<See_Jevent>(sys);};
}

Post::Post(System& sys) : Command_router(sys)
{
    registry_[Verb::SIGNUP] = [&] () {return std::make_unique<Signup>(sys);};
    registry_[Verb::LOGIN] = [&] () {return std::make_unique<Login>(sys);};
    registry_[Verb::LOGOUT] = [&] () {return std::make_unique<Logout>(sys);};
    registry_[Verb::EVENT] = [&] () {return std::make_unique<Create_event>(sys);};
    registry_[Verb::PERIODIC_EVENT] = [&] () {return std::make_unique<Create_Pevent>(sys);};
    registry_[Verb::TASK] = [&] () {return std::make_unique<Create_task>(sys);};
    registry_[Verb::JOIN_EVENT] = [&] () {return std::make_unique<Create_Jevent>(sys);};
    registry_[Verb::CONFIRM_JOIN_EVENT] = [&] () {return std::make_unique<Confirm_Jevent>(sys);};
    registry_[Verb::REJECT_JOIN_EVENT] = [&] () {return std::make_unique<Reject_Jevent>(sys);};
}

Put::Put(System& sys) : Command_router(sys)
{
    registry_[Verb::TASK] = [&] () {return std::make_unique<Edit_task>(sys);};
}

Delete::Delete(System& sys) : Command_router(sys)
{
    registry_[Verb::TASK] = [&] () {return std::make_unique<Delete_task>(sys);};
}

std::vector<std::string> find_by_keys(const std::vector<std::string>& args, std::vector<std::string>& req_keys, std::vector<std::string>& opt_keys, std::vector<bool>& given_opt)
{
    std::vector<std::string> out;
    for (auto req_it = req_keys.begin(); req_it < req_keys.end(); ++req_it) {
        auto it = std::find(args.begin(), args.end() , *req_it);
        if (++it >= args.end())
            throw Status::bad_request();
        out.push_back(*it);
    }

    for (auto opt_it = opt_keys.begin(); opt_it < opt_keys.end(); ++opt_it) {
        auto it = std::find(args.begin(), args.end() , *opt_it);
        if (++it < args.end()){
            out.push_back(*it);
            given_opt.push_back(true);
        }
        else {
            out.push_back("");
            given_opt.push_back(false);
        }
    }
    return out;
}

Report::Report(System& sys) : Command (sys)
{
    req_ = {Parameter::TO};
    opt_ = {Parameter::FROM, Parameter::TYPE};
}

Edit_task::Edit_task(System &sys) : Command (sys)
{
    req_ = {Parameter::TASK_ID};
    opt_ = {Parameter::DATE, Parameter::TIME, Parameter::TITLE, Parameter::DESCRIPTION};
}

Delete_task::Delete_task(System &sys) : Command(sys)
{
    req_ = {Parameter::TASK_ID};
    opt_ = {};
}

Signup::Signup(System &sys) : Command(sys)
{
    req_ = {Parameter::USERNAME, Parameter::PASSWORD};
    opt_ = {};
}

Login::Login(System &sys) : Command(sys)
{
    req_ = {Parameter::USERNAME, Parameter::PASSWORD};
    opt_ = {};
}

Logout::Logout(System &sys) : Command(sys)
{
    req_ = {};
    opt_ = {};
}

Create_event::Create_event(System &sys) : Command(sys)
{
    req_ = {Parameter::DATE, Parameter::START_TIME, Parameter::DURATION, Parameter::TITLE};
    opt_ = {Parameter::DESCRIPTION};
}

Create_task::Create_task(System &sys) : Command(sys)
{
    req_ = {Parameter::DATE, Parameter::TIME, Parameter::TITLE};
    opt_ = {Parameter::DESCRIPTION};
}

Create_Pevent::Create_Pevent(System &sys) : Command(sys)
{
    req_ = {Parameter::TYPE};
    opt_ = {};
    registry_[DAILY] = [&] () {return std::make_unique<Create_PDevent>(sys);};
    registry_[WEEKLY] = [&] () {return std::make_unique<Create_PWevent>(sys);};
    registry_[MONTHLY] = [&] () {return std::make_unique<Create_PMevent>(sys);};
}

Create_PDevent::Create_PDevent(System &sys) : Command(sys)
{
    req_ = {Parameter::START_DATE, Parameter::END_DATE, Parameter::START_TIME, Parameter::DURATION, Parameter::TITLE};
    opt_ = {Parameter::DESCRIPTION};
}

Create_PWevent::Create_PWevent(System &sys) : Command(sys)
{
    req_ = {Parameter::START_DATE, Parameter::END_DATE, Parameter::START_TIME, Parameter::DURATION, Parameter::TITLE, Parameter::WEEKDAYS};
    opt_ = {Parameter::DESCRIPTION};
}

Create_PMevent::Create_PMevent(System &sys) : Command(sys)
{
    req_ = {Parameter::START_DATE, Parameter::END_DATE, Parameter::START_TIME, Parameter::DURATION, Parameter::TITLE, Parameter::DAY};
    opt_ = {Parameter::DESCRIPTION};
}

Create_Jevent::Create_Jevent(System &sys) : Command(sys)
{
    req_ = {Parameter::QUESTS, Parameter::DATE, Parameter::START_TIME, Parameter::END_TIME, Parameter::TITLE};
    opt_ = {Parameter::DESCRIPTION};
}

See_Jevent::See_Jevent(System &sys) : Command(sys)
{
    req_ = {};
    opt_ = {};
}

Confirm_Jevent::Confirm_Jevent(System &sys) : Command(sys)
{
    req_ = {Parameter::INVITATION_ID};
    opt_ = {};
}

Reject_Jevent::Reject_Jevent(System &sys) : Command(sys)
{
    req_ = {Parameter::INVITATION_ID};
    opt_ = {};
}

void Report::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.report(extracted[1], extracted[0], extracted[2], given_opt);
}

void Edit_task::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_edit_task(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], given_opt);
    print_msg(std::cout, Response_code::OK);
}

void Delete_task::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_delete_task(extracted[0]);
    print_msg(std::cout, Response_code::OK);
}

void Signup::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.sign_up(extracted[0], extracted[1]);
    print_msg(std::cout, Response_code::OK);
}

void Login::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.log_in(extracted[0], extracted[1]);
    print_msg(std::cout, Response_code::OK);
}

void Logout::execute(const std::vector<std::string>&)
{
    sys_.logout();
    print_msg(std::cout, Response_code::OK);
}

void Create_event::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_event(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], given_opt);
    print_msg(std::cout, Response_code::OK);
}

void Create_Pevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    auto func = registry_.find(extracted[0]);
    if (func == registry_.end())    throw Status::bad_request();
    func->second()->execute(tokens);
    print_msg(std::cout, Response_code::OK);
}

void Create_PDevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_PDevent(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], extracted[5], given_opt);
}

void Create_PWevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_PWevent(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], extracted[6], extracted[5], given_opt);
}

void Create_PMevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_PMevent(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], extracted[6], extracted[5], given_opt);
}

void Create_task::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_task(extracted[0], extracted[1], extracted[2], extracted[3], given_opt);
    print_msg(std::cout, Response_code::OK);
}

void Create_Jevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_Jevent(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], extracted[5], given_opt);
    print_msg(std::cout, Response_code::OK);
}

void See_Jevent::execute(const std::vector<std::string> &)
{
    sys_.see_invitations();
}

void Confirm_Jevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.confirm_invitation(extracted[0]);
    print_msg(std::cout, Response_code::OK);
}

void Reject_Jevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.reject_invitation(extracted[0]);
    print_msg(std::cout, Response_code::OK);
}