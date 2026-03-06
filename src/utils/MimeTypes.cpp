#include "utils/MimeTypes.hpp"
#include <filesystem>
#include <algorithm> // For std::transform

std::string MimeTypes::get(const std::string& path) {
    std::string ext = std::filesystem::path(path).extension().string();
    
    // Convert to lowercase for case-insensitive matching
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    if (ext == ".html" || ext == ".htm") return "text/html";
    if (ext == ".css") return "text/css";
    if (ext == ".js") return "application/javascript";
    if (ext == ".png") return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".json") return "application/json";
    return "application/octet-stream";
}