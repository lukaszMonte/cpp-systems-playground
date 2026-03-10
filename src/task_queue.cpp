#include "task_queue.h"

bool TaskQueue::push(Task task) {
    std::lock_guard<std::mutex> lock(_mutex);

    if (_closed) {
        return false;
    }

    _tasks.push(std::move(task));
    return true;
}

void TaskQueue::close() {
    std::lock_guard<std::mutex> lock(_mutex);
    _closed = true;
}