#pragma once

#include <functional>
#include <mutex>
#include <queue>

namespace structs {

class TaskQueue {
public:
    using Task = std::function<void()>;

    bool push(Task task);
    bool pop(Task& out_task);
    void close();

private:
    std::mutex _mutex;
    std::queue<Task> _tasks;
    bool _closed = false;
};
}  // namespace structs