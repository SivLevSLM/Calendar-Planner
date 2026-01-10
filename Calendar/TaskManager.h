#pragma once
#include <vector>
#include "TaskStruct.h"

void listTasks(const std::vector<Task>& tasks);
void addTask(std::vector<Task>& tasks);
void deleteTask(std::vector<Task>& tasks);
void editTask(std::vector<Task>& tasks);
void searchTasks(const std::vector<Task>& tasks);
void sortTasks(std::vector<Task>& tasks);
bool isDuplicate(const std::vector<Task>& tasks, const Task& newTask);