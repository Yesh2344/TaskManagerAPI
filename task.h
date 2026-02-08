#ifndef TASK_H
#define TASK_H

#include "config.hpp"

class Task {
public:
    Config config;

    Task(Config config);
    json getTasks();
    json getTask(int id);
    int createTask(const std::string& title, const std::string& description);
    bool updateTask(int id, const std::string& title, const std::string& description);
    bool deleteTask(int id);
};

#endif  // TASK_H