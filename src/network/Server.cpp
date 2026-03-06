#include "network/Server.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>  // This IS used for std::cout
#include <csignal>
#include <cerrno>

static volatile sig_atomic_t g_interrupted = 0;

static void signalHandler(int) {
    g_interrupted = 1;
}

Server::Server(uint16_t port) : serverFd_(-1), running_(true) {
    struct sigaction sa{};
    sa.sa_handler = signalHandler;
    sigaction(SIGINT, &sa, nullptr);

    serverFd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd_ < 0) throw std::runtime_error("Failed to create socket");

    int opt = 1;
    setsockopt(serverFd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(serverFd_, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        throw std::runtime_error("Bind failed");
    }

    if (listen(serverFd_, SOMAXCONN) < 0) {
        throw std::runtime_error("Listen failed");
    }

    std::cout << "Server listening on port " << port << std::endl;
}

Server::~Server() {
    if (serverFd_ >= 0) close(serverFd_);
}

void Server::stop() {
    running_ = false;
}

void Server::start(ConnectionHandler handler) {
    while (running_ && !g_interrupted) {
        struct sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        
        int clientFd = accept(serverFd_, (struct sockaddr*)&clientAddr, &clientLen);
        
        if (clientFd < 0) {
            if (errno == EINTR) continue;
            break;
        }

        handler(std::make_unique<Socket>(clientFd));
    }
}