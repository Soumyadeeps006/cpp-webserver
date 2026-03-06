#pragma once
#include "http/Request.hpp"
// Removed: #include <string_view> (not used)

class Parser {
public:
    static HttpRequest parse(std::string& buffer);
private:
    static bool parseRequestLine(const std::string& line, HttpRequest& req);
    static void parseHeaders(const std::string& headerSection, HttpRequest& req);
};