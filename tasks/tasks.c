#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tasks.h"
#include "../utils/utils.h"

extern Task *tasks;
extern int numTasks;

void loadTasks() {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) return;

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        Task *tmp = realloc(tasks, (numTasks + 1) * sizeof(Task));
        if (tmp == NULL) {
            perror("Failed to allocate memory");
            free(tasks);
            exit(1);
        }
        tasks = tmp;
        sscanf(
            line, "%d %d %[^\n]", 
            &tasks[numTasks].id, 
            &tasks[numTasks].completed, 
            tasks[numTasks].description
        );
        numTasks++;
    }
    fclose(file);
}

void saveTasks() {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }

    for (int i = 0; i < numTasks; i++) {
        fprintf(
            file, "%d %d %s\n", 
            tasks[i].id,
            tasks[i].completed,
            tasks[i].description
        );
    }
    fclose(file);
}

void createTask(const char *desc) {
    if (strlen(desc) >= MAX_DESC_LEN) {
        printf("Description too long (max %d chars)\n", MAX_DESC_LEN - 1);
        return;
    }
    Task *tmp = realloc(tasks, (numTasks + 1) * sizeof(Task));
    if (tmp == NULL) {
        perror("Failed to allocate memory");
        free(tasks);
        exit(1);
    }
    tasks = tmp;
    strcpy(tasks[numTasks].description, desc);
    tasks[numTasks].completed = 0;
    tasks[numTasks].id = newID(tasks, numTasks);
    numTasks++;
    saveTasks();
    printf("Task added: %s\n", desc);
}

void listTasks() {
    if (numTasks == 0) {
        printf("No tasks\n");
        return;
    }

    int width = countNumbers(tasks, numTasks);

    printf("%*s | [✓]/[◦] | Description\n", width, "ID");
    for (int i = 0; i < numTasks; i++) {
        printf(
            "%*d |   [%s]   | %s\n",
            width, tasks[i].id,
            tasks[i].completed ? "✓" : "◦",
            tasks[i].description
        );
    }
}

void completeTaskById(const int id) {
    for (int i = 0; i < numTasks; i++) {
        if (tasks[i].id == id) {
            tasks[i].completed = 1;
            saveTasks();
            printf("Task with ID %d completed\n", id);
            return;
        }
    }
    printf("Task with ID %d not found", id);
}

void deleteTaskById(const int id) {
    int index = getIndexTaskById(tasks, numTasks, id);
    if (index == -1) {
        printf("Task with ID %d not found\n", id);
        return;
    }
    for (int i = index; i < numTasks - 1; i++) {
        tasks[i] = tasks[i+1];
    }
    numTasks--;
    if (numTasks > 0) {
        Task *tmp = realloc(tasks, numTasks * sizeof(Task));
        if (tmp != NULL)
            tasks = tmp;
    } else {
        free(tasks);
        tasks = NULL;
    }
    saveTasks();
    printf("Task with ID %d deleted\n", id);
}