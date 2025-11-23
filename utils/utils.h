#ifndef UTILS_H
#define UTILS_H

#include "../core.h"

int countNumbers(const Task *tasks, int numTasks);
int getIndexTaskById(const Task *tasks, int numTasks, int id);
int newID(const Task *tasks, int numTasks);
void printHelp(void);

#endif
