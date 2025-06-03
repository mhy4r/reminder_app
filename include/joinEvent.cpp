#include "joinEvent.hpp"

Jevent::Jevent(int id, Date date, int s_time, int duration, std::string title, std::string descrption, std::vector<std::string> guests, std::string host, std::vector<bool> given_opt)
: Event(id, title, descrption, s_time, duration, date, given_opt), guests_(guests), host_name_(host)
{}