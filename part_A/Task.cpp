#include "Task.h"
#include <stdexcept>
#include <string>

Task::Task() : taskId(0), description(""), priority(0) {}

Task::Task(int taskId, const std::string& description, int priority)
    : taskId(taskId), description(description), priority(priority) {
    // TODO: Optionally validate that priority is in {0, 1, 2}.
    if(priority < 0 || priority > 2)
        throw std::invalid_argument("priority can take only value from {0, 1, 2}");

    // else if(description.empty())
    //     throw std::invalid_argument("description cannot be empty");

    // if(taskId < 0)
    //     throw std::invalid_argument("taskId cannot be negative");

    // throw std::runtime_error("Not implemented yet");
}

std::string Task::toString() const {
    // TODO: Return exactly: Task(id=<id>, desc="<description>", priority=<priority>)
    // Example: Task(id=1, desc="Task-1", priority=2)
    return "Task(id=" + std::to_string(this->taskId) + ", desc=\"" + this->description + "\", priority=" + std::to_string(this->priority) + ")";
    
    // throw std::runtime_error("Not implemented yet");

}
