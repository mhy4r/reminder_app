#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <algorithm>
#include <functional>
#include <vector>
#include <unordered_map>
#include <string>
#include "exception.hpp"
#include "constants.hpp"
#include "system.hpp"

class System;

class Command {
    public:
        Command(System& sys) : sys_(sys){}
        virtual void execute(const std::vector<std::string> &tokens) = 0;
    protected:
        System& sys_;
        std::vector<std::string> req_;
        std::vector<std::string> opt_;
};

using cmd_factory = std::function<std::unique_ptr<Command>()>;

class Command_router : public Command {
    public:
        Command_router (System& sys);
        void execute(const std::vector<std::string> &tokens) override;
    protected:
        std::unordered_map<std::string, cmd_factory> registry_;
};

class Get : public Command_router {
    public:
        Get (System& sys);
};

class Post : public Command_router {
    public:
        Post (System& sys);
};

class Put : public Command_router {
    public:
        Put (System& sys);
};

class Delete : public Command_router {
    public:
        Delete (System& sys);
};

class Report : public Command {
    public:
        Report(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Edit_task : public Command {
    public:
        Edit_task(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Delete_task : public Command {
    public:
        Delete_task(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Signup : public Command {
    public:
        Signup(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Login : public Command {
    public:
        Login(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Logout : public Command {
    public:
        Logout(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Create_event : public Command {
    public:
        Create_event(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Create_Pevent : public Command {
    public:
        Create_Pevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
    private:
        std::unordered_map<std::string, cmd_factory> registry_;
};

class Create_PDevent : public Command {
    public:
        Create_PDevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Create_PWevent : public Command {
    public:
        Create_PWevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Create_PMevent : public Command {
    public:
        Create_PMevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Create_task : public Command {
    public:
        Create_task(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Create_Jevent : public Command {
    public:
        Create_Jevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class See_Jevent : public Command {
    public:
        See_Jevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Confirm_Jevent : public Command {
    public:
        Confirm_Jevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

class Reject_Jevent : public Command {
    public:
        Reject_Jevent(System& sys);
        void execute(const std::vector<std::string> &tokens) override;
};

std::vector<std::string> find_by_keys(const std::vector<std::string>& args, std::vector<std::string>& req_keys, std::vector<std::string>& opt_keys, std::vector<bool>& given_opt);

#endif // COMMAND_HPP