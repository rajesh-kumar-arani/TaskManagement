#ifndef TASK_QUEUE_H
#define TASK_QUEUE_H

#include "Task.h"
#include <string>

struct QueueNode {
    Task task;
    QueueNode* next;

    explicit QueueNode(const Task& task) : task(task), next(nullptr) {}
};

class TaskQueue {
public:
    TaskQueue();
    ~TaskQueue();

    // Disable copy to avoid shallow-copy double-free issues in starter code.
    TaskQueue(const TaskQueue&) = delete;
    TaskQueue& operator=(const TaskQueue&) = delete;

    void enqueue(const Task& task);
    void insertFirst(const Task& task);   // prepend
    Task dequeue();       // throws EmptyQueueException
    const Task& front() const; // throws EmptyQueueException
    bool isEmpty() const;
    int size() const;
    std::string toString() const;

private:
    QueueNode* head_;
    QueueNode* tail_;
    int size_;
};

#endif // TASK_QUEUE_H
