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

std::vector<std::string> tokenize(const std::string& line)
{
    std::vector<std::string> tokens;
    std::string current;
    bool in_quotes = false;

    for (char c : line) {
        if (c == QUOTATION) {
            in_quotes = !in_quotes;
            current.push_back(c);
        }
        else if (std::isspace(static_cast<unsigned char>(c)) && !in_quotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
        else
            current.push_back(c);
    }
    if (!current.empty())
        tokens.push_back(current);

    return tokens;
}