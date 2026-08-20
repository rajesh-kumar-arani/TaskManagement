#include "TaskManager.h"
#include <stdexcept>
#include <string>

TaskManager::TaskManager() {}

TaskManager::~TaskManager() {
    // Member destructors free owned memory once Part A is implemented.
}

void TaskManager::receiveTask(const Task& task) {
    // TODO: Route task based on priority in O(1) time:
    // 0 -> enqueue to inbox_
    // 1 -> insertFirst to inbox_
    // 2 -> insertFirst to timeline_ (bypasses inbox entirely)
    if(task.priority == 0)
        inbox_.enqueue(task);

    else if(task.priority == 1)
        inbox_.insertFirst(task);

    else    
        timeline_.insertFirst(task);
    // throw std::runtime_error("Not implemented yet");
}

int TaskManager::processNextTask() {
    // TODO: If inbox_ is empty, return -1.
    if(inbox_.isEmpty())
        return -1;
    // Otherwise dequeue, insertLast into timeline_, and return the taskId.
    Task t = inbox_.dequeue();
    timeline_.insertLast(t);

    return t.taskId;
    // throw std::runtime_error("Not implemented yet");
}

int TaskManager::deleteTask(int taskId) {
    // TODO: Find and remove taskId from timeline_.
    // If not found, return -1.
    if(timeline_.find(taskId) == nullptr)
        return -1;
    // If found, push the removed Task onto undoHistory_ and return taskId.
    Task* t = timeline_.find(taskId);
    Task task = *t;
    timeline_.remove(taskId);
    undoHistory_.push(task);
    
    return taskId;
    // throw std::runtime_error("Not implemented yet");
}

int TaskManager::completeTask(int taskId) {
    // TODO: Find and remove taskId from timeline_.
    // Do NOT push onto undoHistory_. Return taskId or -1.
    if(timeline_.find(taskId) == nullptr)
        return -1;
    
    timeline_.remove(taskId);
    
    return taskId;
    // throw std::runtime_error("Not implemented yet");
}

int TaskManager::completeTask() {
    // TODO: Remove the task at the front of the timeline_.
    if(timeline_.isEmpty())
        return -1;
    // Do NOT push onto undoHistory_. Return its taskId or -1 if empty.
    Task t = timeline_.removeFirst();

    return t.taskId;
    // throw std::runtime_error("Not implemented yet");
}

int TaskManager::undo() {
    // TODO: If undoHistory_ is empty, return -1.
    if(undoHistory_.isEmpty())
        return -1;

    Task t = undoHistory_.pop();
    timeline_.insertLast(t);

    return t.taskId;
    // Otherwise pop, insertLast into timeline_, and return the taskId.
    // throw std::runtime_error("Not implemented yet");
}

std::string TaskManager::printTimeline() const {
    // TODO: Return timeline_.toString().
    return timeline_.toString();
    // throw std::runtime_error("Not implemented yet");
}
