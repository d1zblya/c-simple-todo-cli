#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils/utils.h"
#include "tasks/tasks.h"

Task *tasks = NULL;
int numTasks = 0;


int main(int argc, char *argv[]) {
    loadTasks();

    if (argc < 2) {
        printHelp();
        free(tasks);
        return 0;
    }

    char *command = argv[1];

    if (strcmp(command, "add") == 0) {
        if (argc < 3) {
            printf("Missing description\n");
        } else {
            createTask(argv[2]);
        }
    } else if (strcmp(command, "list") == 0) {
        listTasks();
    } else if (strcmp(command, "complete") == 0) {
        if (argc < 3) {
            printf("Missing task number\n");
        } else {
            completeTaskById(atoi(argv[2]));
        }
    } else if (strcmp(command, "delete") == 0) {
        if (argc < 3) {
            printf("Missing task number\n");
        } else {
            deleteTaskById(atoi(argv[2]));
        }
    } else if (strcmp(command, "help") == 0) {
        printHelp();
    } else {
        printf("Unknown command: %s\n", command);
        printHelp();
    }

    free(tasks);
    return 0;
}