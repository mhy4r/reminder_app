#ifndef CALENDAROBJ_HPP
#define CALENDAROBJ_HPP

#include <string>
#include "date.hpp"

enum class Mode {
    event, periodic_event, task, anymode
};

extern const Enum_converter<Mode> Mode_conv;

class Calendar_object {
    public:
        Calendar_object(int id, std::string title, std::string description, Date date, Date finish_date, int time, std::vector<bool> given_opt);
        int get_id() {return id_;}
        Date get_date() {return date_;}
        Date get_finish_date() {return finish_date_;}
        int get_start_hour() {return time_;}
        int get_step() {return step_;}
        void set_date(const Date& date) {date_ = date;}
        void set_time(const int& time) {time_ = time;}
        void set_title(std::string& title) {title_ = title;}
        void set_description(std::string& description) {description_ = description;}
        void update_given_opt(std::vector<bool> given_opt) {given_opt_ = given_opt;}
        virtual void report_on(Date date) = 0;
        virtual bool is_on_day(Date date) = 0;
        virtual Mode what() const = 0;
        void base_report(std::ostream& out, const Date& date, const std::string& type_str, const std::string& time_str, const std::string& extra) const;
    protected:
        int time_;
        int step_;
        Date date_;
        Date finish_date_;
    private:
        std::string title_;
        std::string description_;
        std::vector<bool> given_opt_;
        int id_;
};

#endif //CALENDAROBJ_HPP