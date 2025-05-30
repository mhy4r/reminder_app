#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <iostream>
#include <string>
#include <unordered_map>

inline const int DEFAULT_DATE_MOD7 = 6;
inline const char DATE_SPLITOR = '/';
inline const std::string QUESTION_MARK = "?";
inline const std::string EVENT = "event";
inline const std::string PERIODIC_EVENT = "periodic_event";
inline const std::string TASK = "task";

namespace Response {
    inline const std::string OK = "OK";
    inline const std::string EMPTY = "Empty";
    inline const std::string NOT_FOUND = "Not Found";
    inline const std::string BAD_REQUEST = "Bad Request";
    inline const std::string PERMISSION_DENIED = "Permission Denied";
    inline const std::string OVERLAP = "Overlap";
    inline const std::string HOLIDAY_ERROR = "Holiday Found";
};

namespace Verb {
    inline const std::string SIGNUP = "signup";
    inline const std::string LOGIN = "login";
    inline const std::string LOGOUT = "logout";
    inline const std::string EVENT = "event";
    inline const std::string PERIODIC_EVENT = "periodic_event";
    inline const std::string TASK = "task";
    inline const std::string REPORT = "report";
};

namespace Parameter {
    inline const std::string USERNAME = "username";
    inline const std::string PASSWORD = "password";
    inline const std::string TO = "to";
    inline const std::string FROM = "from";
    inline const std::string TYPE = "type";
    inline const std::string TASK_ID = "task_id";
    inline const std::string DATE = "date";
    inline const std::string TIME = "time";
    inline const std::string TITLE = "title";
    inline const std::string DESCRIPTION = "description";
    inline const std::string START_DATE = "start_date";
    inline const std::string END_DATE = "end_date";
    inline const std::string START_TIME = "start_time";
    inline const std::string DURATION = "duration";
    inline const std::string WEEKDAYS = "week_days";
    inline const std::string DAY = "day";
};

inline void print_msg (const std::string& msg)
{
    std::cout << msg << std::endl;
}

#endif //CONSTANTS_HPP