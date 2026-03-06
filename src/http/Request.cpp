#include "http/Request.hpp"
#include <sstream>
#include <algorithm>

bool Request::parse(const std::string& raw_request) {
    std::istringstream stream(raw_request);
    std::string line;

    // Parse Request Line (e.g., GET /index.html HTTP/1.1)
    if (!std::getline(stream, line)) return false;
    std::istringstream request_line(line);
    if (!(request_line >> method >> path >> version)) return false;

    // Parse Headers
    while (std::getline(stream, line) && line != "\r" && !line.empty()) {
        auto separator = line.find(':');
        if (separator != std::string::npos) {
            std::string key = line.substr(0, separator);
            std::string value = line.substr(separator + 1);
            // Trim leading whitespace from value
            size_t start = value.find_first_not_of(" \t");
            if (start != std::string::npos) value = value.substr(start);
            headers[key] = value;
        }
    }

    // Parse Body (remaining content)
    std::stringstream body_stream;
    body_stream << stream.rdbuf();
    body = body_stream.str();

    return true;
}

std::string Request::getHeader(const std::string& key) const {
    auto it = headers.find(key);
    return (it != headers.end()) ? it->second : "";
}