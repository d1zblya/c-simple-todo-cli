#include "utils.h"
#include <stdio.h>

int countNumbers(const Task *tasks, int numTasks) {
    int maxID = 0;
    for (int i = 0; i < numTasks; i++) {
        if (tasks[i].id > maxID) maxID = tasks[i].id;
    }
    int width = 1;
    for (int t = maxID; t >= 10; t /= 10) width++;
    return width;
}

int getIndexTaskById(const Task *tasks, int numTasks, int id) {
    for (int i = 0; i < numTasks; i++) {
        if (tasks[i].id == id) {
            return i;
        }
    }
    return -1;
}

int newID(const Task *tasks, int numTasks) {
    int maxID = -1;
    for (int i = 0; i < numTasks; i++) {
        maxID = tasks[i].id > maxID ? tasks[i].id : maxID;
    }
    return maxID + 1;
}

void printHelp() {
    printf("Usage: todo <command> [args]\n");
    printf("Commands:\n");
    printf("  add \"description\"    - Add a new task\n");
    printf("  list                 - List all tasks\n");
    printf("  complete <id>    - Mark task as completed\n");
    printf("  delete <id>      - Delete a task\n");
    printf("  help                 - Show this help\n");
}