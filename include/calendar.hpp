#ifndef CALENDAR_HPP
#define CALENDAR_HPP

#include <map>
#include <memory>
#include <vector>
#include "date.hpp"
#include "event.hpp"

class Calendar {
    public:
    private:
        std::map<Date, std::vector<std::shared_ptr<Event>>> data_;
};

#endif //CALENDAR_HPP