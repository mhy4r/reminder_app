#ifndef JOIN_EVENT_HPP
#define JOIN_EVENT_HPP

#include "event.hpp"

class Jevent : public Event {
    public:
        Jevent(int id, Date date, Time s_time, int duration, std::string title, std::string descrption, std::vector<std::string> guests, std::string host, std::vector<bool> given_opt);
        void show_invite_info();
        Mode what() const override {return Mode::join_event;}
        void report_on(Date date) override;
        int get_num_acceptions() const { return acceptions_; }
        void inc_accepted() { ++acceptions_; }
        std::string get_hostname() { return host_name_; }
    private:
        std::string host_name_;
        std::vector<std::string> guests_;
        int acceptions_;
};


#endif //JOIN_EVENT_HPP