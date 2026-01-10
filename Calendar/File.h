#pragma once
#include <vector>
#include <string>
#include "TaskStruct.h"

void saveTasks(const std::vector<Task>& tasks, const std::string& filename);
void loadTasks(std::vector<Task>& tasks, const std::string& filename);