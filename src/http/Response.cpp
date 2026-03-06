#include "http/Response.hpp"
#include <sstream>  // This IS used for std::ostringstream

HttpResponse::HttpResponse(StatusCode status) : statusCode_(status) {
    switch (status) {
        case OK: statusText_ = "OK"; break;
        case NotFound: statusText_ = "Not Found"; break;
        case BadRequest: statusText_ = "Bad Request"; break;
        case Forbidden: statusText_ = "Forbidden"; break;
    }
}

void HttpResponse::setHeader(const std::string& key, const std::string& value) {
    headers_[key] = value;
}

void HttpResponse::setBody(const std::string& body) {
    body_ = body;
    headers_["Content-Length"] = std::to_string(body_.size());
}

std::string HttpResponse::toString() const {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << statusCode_ << " " << statusText_ << "\r\n";
    for (const auto& [key, value] : headers_) {
        oss << key << ": " << value << "\r\n";
    }
    oss << "\r\n" << body_;
    return oss.str();
}