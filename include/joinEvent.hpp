#ifndef JOIN_EVENT_HPP
#define JOIN_EVENT_HPP

#include "event.hpp"

class Jevent : public Event {
    public:
        Jevent(int id, Date date, int s_time, int duration, std::string title, std::string descrption, std::vector<std::string> guests, std::string host, std::vector<bool> given_opt);
        void show_invite_info();
        void report_on(Date date) override;
        bool is_accepted() { return is_accepted_; }
        void set_accepted() { is_accepted_ = true; }
        std::string get_hostname() { return host_name_; }
    private:
        std::string host_name_;
        std::vector<std::string> guests_;
        bool is_accepted_;
};


#endif //JOIN_EVENT_HPP