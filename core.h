#ifndef CORE_H
#define CORE_H

#define MAX_DESC_LEN 128
#define FILENAME "data/todo.txt"

typedef struct {
    int id;
    char description[MAX_DESC_LEN];
    int completed;
} Task;

#endif