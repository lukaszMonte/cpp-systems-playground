#include "task_queue.h"

namespace structs {

bool TaskQueue::push(Task task) {
    std::lock_guard<std::mutex> lock(_mutex);

    if (_closed) {
        return false;
    }

    _tasks.push(std::move(task));
    return true;
}

bool TaskQueue::pop(Task& task) {
    std::lock_guard<std::mutex> lock(_mutex);

    if (_tasks.empty()) {
        return false;
    }

    task = std::move(_tasks.front());
    _tasks.pop();
    return true;
}

void TaskQueue::close() {
    std::lock_guard<std::mutex> lock(_mutex);
    _closed = true;
}
}  // namespace structs