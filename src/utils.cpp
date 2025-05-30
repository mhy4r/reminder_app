#include "utils.hpp"

std::vector<std::string> split_commas(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string token;
    while (std::getline(iss >> std::ws, token, WEEKDAYS_DELIMITER)) {
        tokens.push_back(token);
    }
    return tokens;
}

std::vector<std::string> tokenize(const std::string& line) {
    std::istringstream iss(line);
    return {std::istream_iterator<std::string>(iss),
            std::istream_iterator<std::string>()};
}