#ifndef CALENDAROBJ_HPP
#define CALENDAROBJ_HPP

#include <string>
#include "date.hpp"

class Cln_obj {
    public:
        Cln_obj(int id, std::string title, std::string description, Date date);
        int get_id() {return id_;}
        Date get_date() {return date_;}
        virtual ~Cln_obj() = default;
    protected:
        Date date_;
    private:
        int id_;
        std::string title_;
        std::string description_;
};

#endif //CALENDAROBJ_HPP