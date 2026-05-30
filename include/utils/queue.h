#ifndef QUEUE_H
#define QUEUE_H

#include <cstdint>
#include <stddef.h>
#include <atomic>
#include <assert.h>

#define QUEUE_ALIGNMENT 64

/**
 * @brief A single-producer, single-consumer lock-free queue
 *
 * @tparam TDataType The type of data to be stored in the queue
 * @tparam TSize The size of the queue (must be a power of 2)
 */
template <typename TDataType, size_t TSize>
class SPSCQueue
{
    static_assert(TSize >= 2, "Queue size must be at least 2");
    static_assert(std::has_single_bit(TSize), "Size of the queue must be power of 2");

public:
    SPSCQueue();
    ~SPSCQueue() = default;

    /**
     * @brief Enqueue an item into the queue
     * 
     * @param item The item to be enqueued
     * @return true if the item was enqueued successfully, false if the queue is full
     */
    bool enqueue(const TDataType &item);

    /**
     * @brief Dequeue an item from the queue
     * 
     * @param item A reference to store the dequeued item
     * @return true if an item was dequeued successfully, false if the queue is empty
     */
    bool dequeue(TDataType &item);

private:
    alignas(QUEUE_ALIGNMENT) std::atomic<size_t> head{0};
    alignas(QUEUE_ALIGNMENT) std::atomic<size_t> tail{0};
    alignas(QUEUE_ALIGNMENT) TDataType buffer[TSize];
};

template <typename TDataType, size_t TSize>
SPSCQueue<TDataType, TSize>::SPSCQueue()
{
}


template <typename TDataType, size_t TSize>
bool SPSCQueue<TDataType, TSize>::enqueue(const TDataType &item)
{
    size_t currentTail = tail.load(std::memory_order_relaxed);
    size_t nextTail = (currentTail + 1) % TSize;

    if (nextTail == head.load(std::memory_order_acquire))
    {
        return false; // Queue is full
    }

    buffer[currentTail] = item;
    tail.store(nextTail, std::memory_order_release);
    return true;
}

template <typename TDataType, size_t TSize>
bool SPSCQueue<TDataType, TSize>::dequeue(TDataType &item)
{
    size_t currentHead = head.load(std::memory_order_relaxed);

    if (currentHead == tail.load(std::memory_order_acquire))
    {
        return false; // Queue is empty
    }

    item = buffer[currentHead];
    head.store((currentHead + 1) % TSize, std::memory_order_release);
    return true;
}

#endif // QUEUE_H
