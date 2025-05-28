#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include "exception.hpp"

template<typename E>
class Enum_converter {
    public:
        Enum_converter(std::initializer_list<std::pair<const std::string, E>> list);
        E from_string(const std::string &s) const;
        const std::string& to_string(E e) const;

    private:
        std::unordered_map<std::string, E> str2enum_;
        std::unordered_map<E, std::string> enum2str_;
};


#endif // UTILS_HPP