#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <iostream>
#include <string>
#include <unordered_map>

inline const int DEFAULT_DATE_MOD7 = 6;
inline const char DATE_SPLITOR = '/';

namespace Response {
    inline const std::string OK = "OK";
    inline const std::string EMPTY = "Empty";
    inline const std::string NOT_FOUND = "Not Found";
    inline const std::string BAD_REQUEST = "Bad Request";
    inline const std::string PERMISSION_DENIED = "Permission Denied";
    inline const std::string OVERLAP = "Overlap";
    inline const std::string HOLIDAY_ERROR = "Holiday Found";
};

inline void print_msg (const std::string& msg)
{
    std::cout << msg << std::endl;
}

#endif //CONSTANTS_HPP