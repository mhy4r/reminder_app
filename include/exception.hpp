#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <stdexcept>
#include "constants.hpp"

namespace Status {
    using inArg = std::invalid_argument;

    class empty : public inArg {
        public:
            empty() : inArg(Response::EMPTY) {}
    };

    class not_found : public inArg {
        public:
            not_found() : inArg(Response::NOT_FOUND) {}
    };

    class bad_request : public inArg {
        public:
            bad_request() : inArg(Response::BAD_REQUEST) {}
    };

    class permission_denied : public inArg {
        public:
            permission_denied() : inArg(Response::PERMISSION_DENIED) {}
    };

    class over_lap : public inArg {
        public:
            over_lap() : inArg(Response::OVERLAP) {}
    };

    class holiday_error : public inArg {
        public:
            holiday_error() : inArg(Response::HOLIDAY_ERROR) {}
    };
}


#endif //EXCEPTION_HPP