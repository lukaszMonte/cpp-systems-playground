#include "task_queue.h"

#include <gtest/gtest.h>

TEST(TaskQueueTest, PushFailsAfterClose)
{
    TaskQueue queue;

    queue.close();

    const bool pushed = queue.push([]{});
    EXPECT_FALSE(pushed);
}