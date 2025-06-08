#ifndef TIME_HPP
#define TIME_HPP

#include "exception.hpp"

struct Time {
    explicit Time (int h) {
        if (h < 0 || h > 23)    throw Status::bad_request();
        hour = h;
    }
    int hour;
};

#endif // TIME_HPP