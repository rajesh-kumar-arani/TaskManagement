#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
public:
    int taskId;
    std::string description;
    int priority; // 0 - standard, 1 - urgent, 2 - emergency

    Task();
    Task(int taskId, const std::string& description, int priority);
    std::string toString() const;
};

#endif // TASK_H
