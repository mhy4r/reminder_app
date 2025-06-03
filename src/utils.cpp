#include "utils.hpp"

std::string trim_string(const std::string &str)
{
    size_t start = 0;
    size_t end = str.size();

    if (start < end && str[start] == '"')
        ++start;
    if (end > start && str[end - 1] == '"')
        --end;
    return str.substr(start, end - start);
}

std::string quotationize_string(const std::string &str)
{
    std::string out = trim_string(str);
    return '"' + out + '"';
}

std::vector<std::string> split_with_delim(const std::string &line, const char &delim)
{
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string token;
    while (std::getline(iss >> std::ws, token, delim)) {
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