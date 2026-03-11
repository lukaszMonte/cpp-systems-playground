#include "task_queue.h"

#include <gtest/gtest.h>

TEST(TaskQueueTest, PushFailsAfterClose)
{
    structs::TaskQueue queue;
    queue.close();

    const bool pushed = queue.push([] {});

    EXPECT_FALSE(pushed);
}

TEST(TaskQueueTest, PushSucceedsWhenQueueIsOpen)
{
    structs::TaskQueue queue;
    const bool pushed = queue.push([] {});

    EXPECT_TRUE(pushed);
}

TEST(TaskQueueTest, PopFailsWhenQueueIsEmpty)
{
    structs::TaskQueue queue;
    structs::TaskQueue::Task task;
    const bool popped = queue.pop(task);

    EXPECT_FALSE(popped);
}

TEST(TaskQueueTest, PopFailsWhenQueueIsClosedAndEmpty)
{
    structs::TaskQueue queue;
    queue.close();

    structs::TaskQueue::Task task;
    const bool popped = queue.pop(task);

    EXPECT_FALSE(popped);
}

TEST(TaskQueueTest, PopSucceedsWhenTaskWasAdded)
{
    structs::TaskQueue queue;
    EXPECT_TRUE(queue.push([]{}));

    structs::TaskQueue::Task task;
    const bool popped = queue.pop(task);

    EXPECT_TRUE(popped);
}

TEST(TaskQueueTest, PopSucceedsAfterCloseIfTaskWasQueuedEarlier)
{
    structs::TaskQueue queue;
    EXPECT_TRUE(queue.push([]{}));
    queue.close();

    structs::TaskQueue::Task task;
    const bool popped = queue.pop(task);

    EXPECT_TRUE(popped);
}

TEST(TaskQueueTest, PopTaskCanBeExecuted)
{
    structs::TaskQueue queue;
    int value = 0;

    EXPECT_TRUE(queue.push([&value]{ value = 42; }));

    structs::TaskQueue::Task task;
    ASSERT_TRUE(queue.pop(task));

    task();
    EXPECT_EQ(value, 42);
}