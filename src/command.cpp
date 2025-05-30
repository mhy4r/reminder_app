#include "command.hpp"

Command_router::Command_router(System &sys) : Command(sys) {}

void Command_router::execute(const std::vector<std::string> &tokens)
{
    auto verb = tokens.begin();
    auto func = registry_.find(*verb);
    if (func == registry_.end())    throw Status::not_found();
    if (*(tokens.begin() + 1) != "?" || tokens.size() < 2)   throw Status::bad_request();
    func->second()->execute({tokens.begin() + 2, tokens.end()});
}

Get::Get(System& sys) : Command_router(sys)
{
    registry_["report"] = [&] () {return std::make_unique<Report>(sys);};
}

Post::Post(System& sys) : Command_router(sys)
{
    registry_["signup"] = [&] () {return std::make_unique<Signup>(sys);};
    registry_["login"] = [&] () {return std::make_unique<Login>(sys);};
    registry_["logout"] = [&] () {return std::make_unique<Logout>(sys);};
    registry_["event"] = [&] () {return std::make_unique<Create_event>(sys);};
    registry_["periodic_event"] = [&] () {return std::make_unique<Create_Pevent>(sys);};
    registry_["task"] = [&] () {return std::make_unique<Create_task>(sys);};
}

Put::Put(System& sys) : Command_router(sys)
{
    registry_["task"] = [&] () {return std::make_unique<Edit_task>(sys);};
}

Delete::Delete(System& sys) : Command_router(sys)
{
    registry_["task"] = [&] () {return std::make_unique<Delete_task>(sys);};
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
    req_ = {"to"};
    opt_ = {"from", "type"};
}

Edit_task::Edit_task(System &sys) : Command (sys)
{
    req_ = {"task_id"};
    opt_ = {"date", "time", "title", "description"};
}

Delete_task::Delete_task(System &sys) : Command(sys)
{
    req_ = {"task_id"};
    opt_ = {};
}

Signup::Signup(System &sys) : Command(sys)
{
    req_ = {"username", "password"};
    opt_ = {};
}

Login::Login(System &sys) : Command(sys)
{
    req_ = {"username", "password"};
    opt_ = {};
}

Logout::Logout(System &sys) : Command(sys)
{
    req_ = {};
    opt_ = {};
}

Create_event::Create_event(System &sys) : Command(sys)
{
    req_ = {"date", "start_time", "duration", "title"};
    opt_ = {"description"};
}

Create_task::Create_task(System &sys) : Command(sys)
{
    req_ = {"date", "time", "title"};
    opt_ = {"description"};
}

Create_Pevent::Create_Pevent(System &sys) : Command(sys)
{
    req_ = {"type"};
    opt_ = {};
    registry_["Daily"] = [&] () {return std::make_unique<Create_PDevent>(sys);};
    registry_["Weekly"] = [&] () {return std::make_unique<Create_PWevent>(sys);};
    registry_["Monthly"] = [&] () {return std::make_unique<Create_PMevent>(sys);};
}

Create_PDevent::Create_PDevent(System &sys) : Command(sys)
{
    req_ = {"start_date", "end_date", "start_time", "duration", "title"};
    opt_ = {"description"};
}

Create_PWevent::Create_PWevent(System &sys) : Command(sys)
{
    req_ = {"start_date", "end_date", "start_time", "duration", "title", "week_days"};
    opt_ = {"description"};
}

Create_PMevent::Create_PMevent(System &sys) : Command(sys)
{
    req_ = {"start_date", "end_date", "start_time", "duration", "title", "day"};
    opt_ = {"description"};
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
    sys_.edit_task(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], given_opt);
    print_msg(Response::OK);
}

void Delete_task::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.delete_task(extracted[0]);
    print_msg(Response::OK);
}

void Signup::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.sign_up(extracted[0], extracted[1]);
    print_msg(Response::OK);
}

void Login::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.log_in(extracted[0], extracted[1]);
    print_msg(Response::OK);
}

void Logout::execute(const std::vector<std::string> &tokens)
{
    sys_.logout();
    print_msg(Response::OK);
}

void Create_event::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    sys_.handle_new_event(extracted[0], extracted[1], extracted[2], extracted[3], extracted[4], given_opt);
    print_msg(Response::OK);
}

void Create_Pevent::execute(const std::vector<std::string> &tokens)
{
    std::vector<bool> given_opt;
    auto extracted = find_by_keys(tokens, req_, opt_, given_opt);
    auto func = registry_.find(extracted[0]);
    if (func == registry_.end())    throw Status::bad_request();
    func->second()->execute(tokens);
    print_msg(Response::OK);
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
    print_msg(Response::OK);
}