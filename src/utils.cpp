// #include "utils.hpp"

// template <typename E>
// Enum_converter<E>::Enum_converter(std::initializer_list<std::pair<const std::string, E>> list)
// {
//     for (auto &p : list) {
//         str2enum_[p.first] = p.second;
//         enum2str_[p.second] = p.first;
//     }
// }

// template <typename E>
// E Enum_converter<E>::from_string(const std::string &s) const
// {
//     auto it = str2enum_.find(s);
//     if (it == str2enum_.end())
//         throw Status::bad_request();
//     return it->second;
// }

// template <typename E>
// const std::string &Enum_converter<E>::to_string(E e) const
//  {
//     auto it = enum2str_.find(e);
//     if (it == enum2str_.end())
//         throw Status::bad_request();
//     return it->second;
// }

