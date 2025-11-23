#ifndef TASKS_H
#define TASKS_H

#include "../core.h"

void loadTasks(void);
void saveTasks(void);
void createTask(const char *desc);
void listTasks(void);
void completeTaskById(int id);
void deleteTaskById(int id);

#endif