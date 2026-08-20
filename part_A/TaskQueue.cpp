#include "TaskQueue.h"
#include "EmptyQueueException.h"
#include <stdexcept>
#include <string>

TaskQueue::TaskQueue() : head_(nullptr), tail_(nullptr), size_(0) {}

TaskQueue::~TaskQueue() {
    // TODO: Free all dynamically allocated nodes.
    // Starter stub intentionally does not throw from the destructor.
    while(this->head_) {
        QueueNode* temp = this->head_;
        this->head_ = this->head_->next;
        delete temp;
        this->size_ -= 1;
    }
}

void TaskQueue::enqueue(const Task& task) {
    // TODO: Insert at the rear in O(1) time.
    // (void)task;
    if(this->tail_) {
        this->tail_->next = new QueueNode(task);
        this->tail_ = this->tail_->next;
    }

    else {
        this->head_ = new QueueNode(task);
        this->tail_ = this->head_;
    }

    this->size_ += 1;
    // throw std::runtime_error("Not implemented yet");
}

void TaskQueue::insertFirst(const Task& task) {
    // TODO: Insert at the front in O(1) time.
    // (void)task;
    if(this->head_) {
        QueueNode* first = new QueueNode(task);
        first->next = this->head_;
        this->head_ = first;
    }

    else {
        this->head_ = new QueueNode(task);
        this->tail_ = this->head_;
    }

    this->size_ += 1;
    // throw std::runtime_error("Not implemented yet");
}

Task TaskQueue::dequeue() {
    // TODO: Remove from the front in O(1) time.
    // Throw EmptyQueueException if the queue is empty.
    if(this->size_ == 0)
        throw EmptyQueueException("Queue is Empty");
    
    QueueNode* temp = this->head_;
    this->head_ = this->head_->next;
    this->size_ -= 1;
    Task t = temp->task;

    delete temp;
    
    return t;
    // throw std::runtime_error("Not implemented yet");
}

const Task& TaskQueue::front() const {
    // TODO: Return a const reference to the front task without removing it.
    // Throw EmptyQueueException if the queue is empty.
    if(this->size_ == 0)
        throw EmptyQueueException("Queue is Empty");

    return this->head_->task;
    // throw std::runtime_error("Not implemented yet");
}

bool TaskQueue::isEmpty() const {
    // TODO: Return true iff the queue contains no tasks.
    return this->size_ == 0;
    // throw std::runtime_error("Not implemented yet");
}

int TaskQueue::size() const {
    // TODO: Return the number of tasks currently in the queue.
    return this->size_;
    // throw std::runtime_error("Not implemented yet");
}

std::string TaskQueue::toString() const {
    // TODO: Return "[id1, id2, ...]" from front to rear (ids only), or "[]" if empty.
    if(this->isEmpty())
        return "[]";

    std::string result = "[";

    QueueNode* curr = this->head_;

    while(curr) {
        result += std::to_string(curr->task.taskId);
        curr = curr->next;

        if(curr)
            result += ", ";
    }

    result += "]";
    
    return result;
    // throw std::runtime_error("Not implemented yet");
}
