#include "calendarObject.hpp"

Cln_obj::Cln_obj(int id, std::string title, std::string description, Date date, Date finish_date, int time)
: id_(id), title_(title), description_(description), date_(date), finish_date_(finish_date)
{
    if (time < 0 || time > 23) {
        throw Status::bad_request();
    }
    time_ = time;
}