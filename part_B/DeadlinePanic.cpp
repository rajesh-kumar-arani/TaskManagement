#include "Task.h"
#include "TaskManager.h"

#include <sstream>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;
/*
 * DeadlinePanic.cpp
 *
 * Reads an input file of Task Manager operations and prints results for
 * every non-RECEIVE action, as specified in the assignment handout.
 *
 * Usage: ./DeadlinePanic <inputfile>
 *
 * Implement the operation loop below. You MUST drive the simulation only
 * through TaskManager (which in turn uses your Part A ADTs).
 */

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <inputfile>" << std::endl;
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Failed to open input file: " << argv[1] << std::endl;
        return 1;
    }

    // TODO: Implement the Deadline Panic driver.
    //
    // Pseudocode:
    //   TaskManager manager;
    //   read N
    //   for opNum = 1..N:
    //     read line, extract actionId
    //     switch actionId:
    //       1 RECEIVE  taskId priority
    //           -> manager.receiveTask(Task(taskId, "Task-<id>", priority))
    //       2 PROCESS
    //           -> print: opNum << " " << manager.processNextTask()
    //       3 DELETE   taskId
    //           -> print: opNum << " " << manager.deleteTask(taskId)
    //       4 COMPLETE [taskId]
    //           -> if taskId is provided: print opNum << " " << manager.completeTask(taskId)
    //           -> if NO taskId provided: print opNum << " " << manager.completeTask()
    //       5 UNDO
    //           -> print: opNum << " " << manager.undo()
    //       6 PRINT
    //           -> print: opNum << " " << manager.printTimeline()
    //
    // Do not print anything for RECEIVE.
    // Do not print extraneous debugging output.
    TaskManager manager;

    int N;
    input >> N;
    // input.ignore(1000, '\n');// the \n is a leftover while taking N input,
                             // which will be counted as line in for loop, hence we ignore here.
    
    input.ignore(2, '\n');
    
    for(int i = 0; i < N; i++) {
        string line;
        getline(input, line);

        stringstream ss(line);
        int actionId;

        ss >> actionId;
        int opNum = i+1;
        switch(actionId) {
            case 1: {
                int taskId, priority;
                ss >> taskId >> priority;
                
                Task task(taskId, "Task-" + to_string(taskId), priority);
                manager.receiveTask(task);
                break;
            }

            case 2: {
                cout << opNum << " " << manager.processNextTask() << endl;
                break;
            }
            
            case 3: {
                int taskId;
                ss >> taskId;
                cout << opNum << " " << manager.deleteTask(taskId) << endl;
                break;
            }

            case 4: {
                int taskId;

                if(ss >> taskId)
                    cout << opNum << " " << manager.completeTask(taskId) << endl;

                else
                    cout << opNum << " " << manager.completeTask() << endl;

                break;
            }

            case 5: {
                cout << opNum << " " << manager.undo() << endl;
                break;
            }

            case 6: {
                cout << opNum << " " << manager.printTimeline() << endl;
                break;
            }

            default:
                cerr << "Unknown Action Id: " << actionId << endl;
        }
    }

    input.close();

    return 0;
    // throw std::runtime_error("Not implemented yet");
}
