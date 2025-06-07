#ifndef EVENT_HPP
#define EVENT_HPP

#include <string>
#include "exception.hpp"
#include "calendarObject.hpp"

class Event : public Calendar_object
{
    public:
        Event(int id, std::string title, std::string description, Time start_time, int duration, Date date, std::vector<bool> given_opt);
        std::pair<int,int> get_interval() {return {time_.hour, time_.hour + duration_};}
        Mode what() const override {return Mode::event;}
        bool is_on_day(Date date) override {return date == date_;}
        void report_on(Date date) override;
    protected:
        int duration_;
};

#endif //EVENT_HPP