#pragma once
#include "network/Socket.hpp"
#include <functional>  // This IS used for std::function
#include <string>      // This IS used for std::string
#include <cstdint>

class Server {
public:
    using ConnectionHandler = std::function<void(SocketPtr)>;

    explicit Server(uint16_t port);
    ~Server();

    void start(ConnectionHandler handler);
    void stop();

private:
    int serverFd_;
    bool running_;
};