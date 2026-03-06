#include "network/Server.hpp"
#include "network/Socket.hpp"
#include "http/Parser.hpp"
#include "http/Response.hpp"
#include "threadpool/ThreadPool.hpp"
#include "utils/MimeTypes.hpp"
#include <fstream>
#include <filesystem>  // This IS used for std::filesystem
#include <iostream>
#include <thread>

namespace fs = std::filesystem;

void handleClient(SocketPtr clientSocket) {
    if (!clientSocket || !clientSocket->isValid()) return;

    char buffer[4096] = {0};
    std::string rawRequest;
    
    int bytesRead = clientSocket->recv(buffer, sizeof(buffer) - 1);
    if (bytesRead <= 0) return;
    
    rawRequest.append(buffer, bytesRead);

    HttpRequest req = Parser::parse(rawRequest);
    HttpResponse res(HttpResponse::OK);

    if (!req.isValid) {
        res = HttpResponse(HttpResponse::BadRequest);
        res.setBody("400 Bad Request");
        clientSocket->send(res.toString());
        return;
    }

    if (req.path.find("..") != std::string::npos) {
        res = HttpResponse(HttpResponse::Forbidden);
        res.setBody("403 Forbidden");
        clientSocket->send(res.toString());
        return;
    }

    std::string rootDir = "./public";
    std::string filePath = req.path == "/" ? rootDir + "/index.html" : rootDir + req.path;

    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        res = HttpResponse(HttpResponse::NotFound);
        res.setBody("404 Not Found");
    } else {
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        res.setHeader("Content-Type", MimeTypes::get(filePath));
        res.setHeader("Connection", "close");
        res.setBody(content);
    }

    clientSocket->send(res.toString());
}

int main() {
    try {
        size_t threads = std::thread::hardware_concurrency();
        if (threads == 0) threads = 4;
        
        ThreadPool pool(threads);
        Server server(8080);

        std::cout << "Starting server with " << threads << " threads..." << std::endl;

        server.start([&pool](SocketPtr client) {
            pool.enqueue([client = std::move(client)](SocketPtr) mutable {
                handleClient(std::move(client));
            });
        });

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}