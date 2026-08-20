#include "TaskStack.h"
#include "EmptyStackException.h"
#include <stdexcept>
#include <string>

TaskStack::TaskStack() : top_(nullptr), size_(0) {}

TaskStack::~TaskStack() {
    // TODO: Free all dynamically allocated nodes.
    // Starter stub intentionally does not throw from the destructor.
    while(this->top_) {
        StackNode* temp = this->top_;
        this->top_ = this->top_->next;
        this->size_--;
        delete temp;
    }
}

void TaskStack::push(const Task& task) {
    // TODO: Push onto the top in O(1) time.
    if(this->top_) {
        StackNode* first = new StackNode(task);
        first->next = this->top_;
        this->top_ = first;
    }

    else {
        this->top_ = new StackNode(task);
    }

    this->size_++;
    // throw std::runtime_error("Not implemented yet");
}

Task TaskStack::pop() {
    // TODO: Pop from the top in O(1) time.
    // Throw EmptyStackException if the stack is empty.
    if(this->size_ == 0)
        throw EmptyStackException("Stack is Empty");

    StackNode* temp = this->top_;
    this->top_ = this->top_->next;
    Task t = temp->task;
    this->size_--;

    delete temp;

    return t;
    // throw std::runtime_error("Not implemented yet");
}

const Task& TaskStack::top() const {
    // TODO: Return a const reference to the top task without removing it.
    // Throw EmptyStackException if the stack is empty.
    if(this->size_ == 0)
        throw EmptyStackException("Stack is Empty");

    return this->top_->task;
    // throw std::runtime_error("Not implemented yet");
}

bool TaskStack::isEmpty() const {
    // TODO: Return true iff the stack contains no tasks.
    return this->size_ == 0;
    // throw std::runtime_error("Not implemented yet");
}

int TaskStack::size() const {
    // TODO: Return the number of tasks currently on the stack.
    return this->size_;
    // throw std::runtime_error("Not implemented yet");
}

std::string TaskStack::toString() const {
    // TODO: Return "[id1, id2, ...]" from top to bottom (ids only), or "[]" if empty.
    std::string result = "[";

    StackNode* curr = this->top_;

    while(curr) {
        result += std::to_string(curr->task.taskId);
        if(curr->next)
            result += ", ";

        curr = curr->next;
    }

    result += "]";

    return result;
    // throw std::runtime_error("Not implemented yet");
}
