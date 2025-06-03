#ifndef UTILS_HPP
#define UTILS_HPP

#include <iterator>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include "exception.hpp"

template<typename E>
class Enum_converter {
public:
    Enum_converter(std::initializer_list<std::pair<const std::string, E>> list) {
        for (auto &p : list) {
            str2enum_[p.first] = p.second;
            enum2str_[p.second] = p.first;
        }
    }

    E from_string(const std::string &s) const {
        auto it = str2enum_.find(s);
        if (it == str2enum_.end()) throw Status::bad_request();
        return it->second;
    }

    const std::string& to_string(E e) const {
        auto it = enum2str_.find(e);
        if (it == enum2str_.end()) throw Status::bad_request();
        return it->second;
    }

private:
    std::unordered_map<std::string, E> str2enum_;
    std::unordered_map<E, std::string> enum2str_;
};

std::string trim_string(const std::string&);
std::string quotationize_string(const std::string&);
std::vector<std::string> split_with_delim(const std::string& line, const char& delim);
std::vector<std::string> tokenize(const std::string& line);

inline void print_msg (std::ostream& out, const std::string& msg)
{
    out << msg << std::endl;
}

#endif // UTILS_HPP