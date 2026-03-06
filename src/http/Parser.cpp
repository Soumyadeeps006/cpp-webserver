#include "http/Parser.hpp"
#include <sstream>
// Removed: #include <algorithm> (not used)

HttpRequest Parser::parse(std::string& buffer) {
    HttpRequest req;
    const std::string delimiter = "\r\n\r\n";
    size_t pos = buffer.find(delimiter);

    if (pos == std::string::npos) {
        return req;
    }

    std::string headerSection = buffer.substr(0, pos);
    std::istringstream stream(headerSection);
    std::string line;

    if (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!parseRequestLine(line, req)) return req;
    }

    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;
        
        size_t sep = line.find(": ");
        if (sep != std::string::npos) {
            req.headers[line.substr(0, sep)] = line.substr(sep + 2);
        }
    }

    req.isValid = true;
    return req;
}

bool Parser::parseRequestLine(const std::string& line, HttpRequest& req) {
    std::istringstream iss(line);
    if (!(iss >> req.method >> req.path >> req.version)) {
        return false;
    }
    return true;
}