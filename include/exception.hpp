#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <stdexcept>
#include "constants.hpp"

namespace Status {
    using in_arg = std::invalid_argument;

    class empty : public in_arg {
        public:
            empty() : in_arg(Response_code::EMPTY) {}
    };

    class not_found : public in_arg {
        public:
            not_found() : in_arg(Response_code::NOT_FOUND) {}
    };

    class bad_request : public in_arg {
        public:
            bad_request() : in_arg(Response_code::BAD_REQUEST) {}
    };

    class permission_denied : public in_arg {
        public:
            permission_denied() : in_arg(Response_code::PERMISSION_DENIED) {}
    };

    class over_lap : public in_arg {
        public:
            over_lap() : in_arg(Response_code::OVERLAP) {}
    };

    class holiday_error : public in_arg {
        public:
            holiday_error() : in_arg(Response_code::HOLIDAY_ERROR) {}
    };
}


#endif //EXCEPTION_HPP