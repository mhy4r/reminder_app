#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <iostream>
#include <string>

namespace Status {
    inline const std::string OK = "OK";
    inline const std::string EMPTY = "Empty";
    inline const std::string NOT_FOUND = "Not Found";
    inline const std::string BAD_REQUEST = "Bad Request";
    inline const std::string PERMISSION_DENIED= "Permission Denied";
}

inline void print_msg (const std::string& msg)
{
    std::cout << msg << std::endl;
}

#endif //CONSTANTS_HPP