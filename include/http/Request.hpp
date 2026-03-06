#pragma once
#include <string>
#include <unordered_map>
#include <vector>

class Request {
public:
    std::string method;
    std::string path;
    std::string version;
    std::unordered_map<std::string, std::string> headers;
    std::string body;

    bool parse(const std::string& raw_request);
    std::string getHeader(const std::string& key) const;
};