#pragma once
#include <string>
#include <unordered_map>

class HttpResponse {
public:
    enum StatusCode { OK = 200, NotFound = 404, BadRequest = 400, Forbidden = 403 };

    HttpResponse(StatusCode status);
    
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& body);
    std::string toString() const;

private:
    int statusCode_;
    std::string statusText_;
    std::unordered_map<std::string, std::string> headers_;
    std::string body_;
};