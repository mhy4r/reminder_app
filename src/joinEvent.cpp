#include "joinEvent.hpp"

Jevent::Jevent(int id, Date date, Time s_time, int duration, std::string title, std::string descrption, std::vector<std::string> guests, std::string host, std::vector<bool> given_opt)
: Event(id, title, descrption, s_time, duration, date, given_opt),  host_name_(host), guests_(guests)
{
    step_ = 1;
    acceptions_= 0;
}

void Jevent::show_invite_info()
{
    std::ostringstream os;
    os << id_ << ": " << title_ << INVITE_LIST_SPLITOR << date_.print_date() << INVITE_LIST_SPLITOR << time_.hour << INVITE_LIST_SPLITOR << time_.hour + duration_;
    print_msg(std::cout, os.str());
}

void Jevent::report_on(Date date)
{
    base_report(date, Mode_conv.to_string(what()), "from " + std::to_string(time_.hour) + " to " + std::to_string(time_.hour + duration_), " hosted by " + host_name_);
}