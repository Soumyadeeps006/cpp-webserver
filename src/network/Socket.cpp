#include "network/Socket.hpp"
#include <unistd.h>
#include <sys/socket.h>
// Removed: #include <stdexcept> (not used)

Socket::Socket(int fd) : fd_(fd) {}

Socket::~Socket() {
    if (fd_ >= 0) {
        close(fd_);
    }
}

Socket::Socket(Socket&& other) noexcept : fd_(other.fd_) {
    other.fd_ = -1;
}

Socket& Socket::operator=(Socket&& other) noexcept {
    if (this != &other) {
        if (fd_ >= 0) close(fd_);
        fd_ = other.fd_;
        other.fd_ = -1;
    }
    return *this;
}

int Socket::send(const std::string& data) const {
    return ::send(fd_, data.c_str(), data.size(), 0);
}

int Socket::recv(char* buffer, size_t size) const {
    return ::read(fd_, buffer, size);
}