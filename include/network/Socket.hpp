#pragma once
#include <string>
#include <memory>

// RAII Wrapper for File Descriptors
class Socket {
public:
    explicit Socket(int fd);
    ~Socket();

    // Non-copyable
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    // Movable
    Socket(Socket&& other) noexcept;
    Socket& operator=(Socket&& other) noexcept;

    int send(const std::string& data) const;
    int recv(char* buffer, size_t size) const;
    int getFd() const { return fd_; }
    bool isValid() const { return fd_ >= 0; }

private:
    int fd_;
};

using SocketPtr = std::unique_ptr<Socket>;