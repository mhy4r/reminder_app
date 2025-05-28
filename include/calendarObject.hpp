#ifndef CALENDAROBJ_HPP
#define CALENDAROBJ_HPP

#include <string>
#include "date.hpp"

enum class Mode {
    event, periodic_event, task
};

static const Enum_converter<Mode> Mode_conv({
    {"event", Mode::event},
    {"periodic_event", Mode::periodic_event},
    {"task", Mode::task},
});

class Cln_obj {
    public:
        Cln_obj(int id, std::string title, std::string description, Date date, Date finish_date, int time);
        int get_id() {return id_;}
        Date get_date() {return date_;}
        Date get_finish_date() {return finish_date_;}
        int get_start_hour() {return time_;}
        int get_step() {return step_;}
        virtual void report_on(Date date) = 0;
        virtual bool is_on_day(Date date) = 0;
        virtual Mode what() = 0;
        virtual ~Cln_obj() = default;
    protected:
        Date date_;
        Date finish_date_;
        int time_;
        std::string title_;
        std::string description_;
        int step_;
    private:
        int id_;
};

#endif //CALENDAROBJ_HPP