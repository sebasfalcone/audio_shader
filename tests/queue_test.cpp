#include <gtest/gtest.h>

#include <thread>
#include <vector>
#include <atomic>

#include "queue.h"

/**
 * Simple sample type used by tests
 */
struct Sample
{
    uint64_t index;
    float left;
    float right;
};

TEST(SPSCQueue, EmptyQueue)
{
    SPSCQueue<int, 8> queue;

    int value = 0;

    EXPECT_FALSE(queue.dequeue(value));
}

TEST(SPSCQueue, FIFOOrder)
{
    SPSCQueue<int, 8> queue;

    EXPECT_TRUE(queue.enqueue(1));
    EXPECT_TRUE(queue.enqueue(2));
    EXPECT_TRUE(queue.enqueue(3));

    int value;

    EXPECT_TRUE(queue.dequeue(value));
    EXPECT_EQ(value, 1);

    EXPECT_TRUE(queue.dequeue(value));
    EXPECT_EQ(value, 2);

    EXPECT_TRUE(queue.dequeue(value));
    EXPECT_EQ(value, 3);

    EXPECT_FALSE(queue.dequeue(value));
}

TEST(SPSCQueue, QueueFull)
{
    SPSCQueue<int, 4> queue;

    EXPECT_TRUE(queue.enqueue(1));
    EXPECT_TRUE(queue.enqueue(2));
    EXPECT_TRUE(queue.enqueue(3));

    // capacity is N-1
    EXPECT_FALSE(queue.enqueue(4));
}

TEST(SPSCQueue, ProducerConsumer)
{
    constexpr size_t NumItems = 1'000'000;

    SPSCQueue<uint64_t, 1024> queue;

    std::atomic<bool> producerDone = false;

    std::thread producer([&]
    {
        for (uint64_t i = 0; i < NumItems; ++i)
        {
            while (!queue.enqueue(i))
            {
                std::this_thread::yield();
            }
        }

        producerDone.store(true, std::memory_order_release);
    });

    std::thread consumer([&]
    {
        uint64_t expected = 0;
        uint64_t value = 0;

        while (!producerDone.load(std::memory_order_acquire) ||
               expected < NumItems)
        {
            if (queue.dequeue(value))
            {
                ASSERT_EQ(value, expected);
                ++expected;
            }
            else
            {
                std::this_thread::yield();
            }
        }

        EXPECT_EQ(expected, NumItems);
    });

    producer.join();
    consumer.join();
}

TEST(SPSCQueue, DataIntegrity)
{
    constexpr size_t NumItems = 100000;

    SPSCQueue<Sample, 1024> queue;

    std::atomic<bool> done = false;

    std::thread producer([&]
    {
        for (uint64_t i = 0; i < NumItems; ++i)
        {
            Sample sample{
                i,
                static_cast<float>(i),
                static_cast<float>(i * 2)
            };

            while (!queue.enqueue(sample))
            {
            }
        }

        done.store(true);
    });

    std::thread consumer([&]
    {
        uint64_t count = 0;
        Sample sample;

        while (!done || count < NumItems)
        {
            if (queue.dequeue(sample))
            {
                EXPECT_EQ(sample.index, count);
                EXPECT_FLOAT_EQ(sample.left, count);
                EXPECT_FLOAT_EQ(sample.right, count * 2.0f);

                ++count;
            }
        }

        EXPECT_EQ(count, NumItems);
    });

    producer.join();
    consumer.join();
}
