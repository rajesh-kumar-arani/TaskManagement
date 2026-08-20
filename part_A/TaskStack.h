#ifndef TASK_STACK_H
#define TASK_STACK_H

#include "Task.h"
#include <string>

struct StackNode {
    Task task;
    StackNode* next;

    explicit StackNode(const Task& task) : task(task), next(nullptr) {}
};

class TaskStack {
public:
    TaskStack();
    ~TaskStack();

    TaskStack(const TaskStack&) = delete;
    TaskStack& operator=(const TaskStack&) = delete;

    void push(const Task& task);
    Task pop();          // throws EmptyStackException
    const Task& top() const; // throws EmptyStackException
    bool isEmpty() const;
    int size() const;
    std::string toString() const;

private:
    StackNode* top_;
    int size_;
};

#endif // TASK_STACK_H
