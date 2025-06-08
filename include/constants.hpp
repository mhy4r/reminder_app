#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <iostream>
#include <string>
#include <unordered_map>

inline const int DAYS_IN_WEEK = 7;
inline const int DAYS_IN_MONTH = 30;
inline const int DAYS_IN_YEAR = 360;
inline const int MONTHS_IN_YEAR = 12;
inline const int DEFAULT_DATE_MOD7 = 6;
inline const char QUOTATION = '\"';
inline const char DATE_SPLITOR = '/';
inline const char WEEKDAYS_DELIMITER = ',';
inline const char GUESTS_DELIMITER = ',';
inline const std::string INVITE_LIST_SPLITOR = " - ";
inline const std::string QUESTION_MARK = "?";
inline const std::string EVENT = "event";
inline const std::string JOIN_EVENT = "join_event";
inline const std::string PERIODIC_EVENT = "periodic_event";
inline const std::string TASK = "task";
inline const std::string DAILY = "Daily";
inline const std::string WEEKLY = "Weekly";
inline const std::string MONTHLY = "Monthly";

namespace Day_name {
    inline const std::string SAT = "Saturday";
    inline const std::string SUN = "Sunday";
    inline const std::string MON = "Monday";
    inline const std::string TUE = "Tuesday";
    inline const std::string WED = "Wednesday";
    inline const std::string THU = "Thursday";
    inline const std::string FRI = "Friday";
};

namespace Response_code {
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
    inline const std::string JOIN_EVENT = "join_event";
    inline const std::string CONFIRM_JOIN_EVENT = "confirm_join_event";
    inline const std::string REJECT_JOIN_EVENT = "reject_join_event";
};

namespace Method {
    inline const std::string GET = "GET";
    inline const std::string POST = "POST";
    inline const std::string PUT = "PUT";
    inline const std::string DELETE = "DELETE";
};

namespace Parameter {
    inline const std::string USERNAME = "username";
    inline const std::string PASSWORD = "password";
    inline const std::string TO = "to";
    inline const std::string FROM = "from";
    inline const std::string TYPE = "type";
    inline const std::string TASK_ID = "task_id";
    inline const std::string INVITATION_ID = "invitation_id";
    inline const std::string DATE = "date";
    inline const std::string TIME = "time";
    inline const std::string TITLE = "title";
    inline const std::string DESCRIPTION = "description";
    inline const std::string START_DATE = "start_date";
    inline const std::string END_DATE = "end_date";
    inline const std::string START_TIME = "start_time";
    inline const std::string END_TIME = "end_time";
    inline const std::string DURATION = "duration";
    inline const std::string WEEKDAYS = "week_days";
    inline const std::string DAY = "day";
    inline const std::string QUESTS = "guests";
};

#endif //CONSTANTS_HPP