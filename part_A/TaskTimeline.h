#ifndef TASK_TIMELINE_H
#define TASK_TIMELINE_H

#include "Task.h"
#include <string>

struct TimelineNode {
    Task task;
    TimelineNode* prev;
    TimelineNode* next;

    explicit TimelineNode(const Task& task)
        : task(task), prev(nullptr), next(nullptr) {}
};

class TaskTimeline {
public:
    TaskTimeline();
    ~TaskTimeline();

    TaskTimeline(const TaskTimeline&) = delete;
    TaskTimeline& operator=(const TaskTimeline&) = delete;

    void insertFirst(const Task& task); // prepend, O(1)
    void insertLast(const Task& task);  // append,  O(1)
    Task removeFirst();                 // removes and returns front task, throws if empty
    bool remove(int taskId);            // true if removed
    Task* find(int taskId);             // nullptr if absent
    void print() const;                 // writes toString() + newline to stdout
    std::string toString() const;
    bool isEmpty() const;
    int size() const;

private:
    TimelineNode* head_;
    TimelineNode* tail_;
    int size_;
};

#endif // TASK_TIMELINE_H
