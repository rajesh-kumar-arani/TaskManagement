#include "TaskTimeline.h"
#include <iostream>
#include <stdexcept>
#include <string>

TaskTimeline::TaskTimeline() : head_(nullptr), tail_(nullptr), size_(0) {}

TaskTimeline::~TaskTimeline() {
    // TODO: Free all dynamically allocated nodes.
    // Starter stub intentionally does not throw from the destructor.
    while(this->head_) {
        TimelineNode* temp = this->head_;
        this->head_ = this->head_->next;
        delete temp;
        this->size_--;
    }
}

void TaskTimeline::insertFirst(const Task& task) {
    // TODO: Prepend in O(1) time.
    if(this->head_) {
        TimelineNode* temp = new TimelineNode(task);
        temp->next = this->head_;
        this->head_->prev = temp;
        this->head_ = temp;
    }

    else {
        this->head_ = this->tail_ = new TimelineNode(task);
    }

    this->size_++;
    // throw std::runtime_error("Not implemented yet");
}

void TaskTimeline::insertLast(const Task& task) {
    // TODO: Append in O(1) time.
    if(this->tail_) {
        TimelineNode* temp = new TimelineNode(task);
        this->tail_->next = temp;
        temp->prev = this->tail_;
        this->tail_ = temp;
    }

    else {
        this->head_ = this->tail_ = new TimelineNode(task);
    }

    this->size_++;
    // throw std::runtime_error("Not implemented yet");
}

Task TaskTimeline::removeFirst() {
    // TODO: Remove and return the first task in O(1) time.
    // Throw std::runtime_error (or a custom exception) if timeline is empty.
    if(this->size_ == 0)
        throw std::runtime_error("Timeline is empty");

    TimelineNode* temp = this->head_;
    this->head_ = this->head_->next;
    this->head_->prev = nullptr;
    Task t = temp->task;
    delete temp;
    this->size_--;

    return t;
    // throw std::runtime_error("Not implemented yet");
}

bool TaskTimeline::remove(int taskId) {
    // TODO: Remove the first node whose taskId matches. Return true on success.
    TimelineNode* curr = this->head_;

    while(curr) {
        if(curr->task.taskId == taskId) {
            if(curr->prev) {
                curr->prev->next = curr->next;
            }

            else {
                this->head_ = curr->next;
            }

            if(curr->next) {
                curr->next->prev = curr->prev;
            }

            else {
                this->tail_ = curr->prev;
            }

            delete curr;
            this->size_--;
            return true;
        }
        curr = curr->next;
    }

    return false;
    // throw std::runtime_error("Not implemented yet");
}

Task* TaskTimeline::find(int taskId) {
    // TODO: Return a pointer to the matching Task, or nullptr if absent.
    TimelineNode* curr = this->head_;

    while(curr) {
        if(curr->task.taskId == taskId) {
            return &(curr->task);
        }
        curr = curr->next;
    }

    return nullptr;
    // throw std::runtime_error("Not implemented yet");
}

void TaskTimeline::print() const {
    // TODO: Print toString() followed by a newline.
    std::cout << this->toString() << std::endl;
    // throw std::runtime_error("Not implemented yet");
}

std::string TaskTimeline::toString() const {
    // TODO: Return "[id1, id2, ...]" from head to tail (ids only), or "[]" if empty.
    if(this->size_ == 0)
        return "[]";

    std::string result = "[";

    TimelineNode* curr = this->head_;
    while(curr) {
        result += std::to_string(curr->task.taskId);
        if(curr->next) {
            result += ", ";
        }
        curr = curr->next;
    } 
    result += "]";

    return result;
    // throw std::runtime_error("Not implemented yet");
}

bool TaskTimeline::isEmpty() const {
    // TODO: Return true iff the timeline contains no tasks.
    return this->size_ == 0;
    // throw std::runtime_error("Not implemented yet");
}

int TaskTimeline::size() const {
    // TODO: Return the number of tasks currently on the timeline.
    return this->size_;
    // throw std::runtime_error("Not implemented yet");
}

