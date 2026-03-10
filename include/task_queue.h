#pragma once

#include <functional>
#include <mutex>
#include <queue>

class TaskQueue {
public:
    using Task = std::function<void()>;

    bool push(Task task);
    void close();

private:
    std::mutex _mutex;
    std::queue<Task> _tasks;
    bool _closed = false;
};