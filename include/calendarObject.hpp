#ifndef CALENDAROBJ_HPP
#define CALENDAROBJ_HPP

#include <string>

class Cln_obj {
    public:
        Cln_obj(int id, std::string title, std::string description);
        int get_id() {return id_;}
    private:
        int id_;
        std::string title_;
        std::string description_;
};








#endif //CALENDAROBJ_HPP