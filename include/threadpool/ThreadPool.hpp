#pragma once
#include <vector>
#include <queue>      // This IS used
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional> // This IS used
#include <memory>     // This IS used
#include "network/Socket.hpp"

class ThreadPool {
public:
    explicit ThreadPool(size_t threads);
    ~ThreadPool();

    void enqueue(std::function<void(SocketPtr)> task);

private:
    std::vector<std::thread> workers_;
    std::queue<std::function<void(SocketPtr)>> tasks_;
    std::mutex queueMutex_;
    std::condition_variable condition_;
    bool stop_;
};