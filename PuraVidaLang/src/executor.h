#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <stddef.h>

typedef enum {
    VALUE_NUMBER,
    VALUE_STRING
} ValueType;

typedef struct {
    ValueType type;
    int number;
    char *string;
} Value;

typedef struct {
    char *name;
    Value value;
} Variable;

typedef struct {
    Variable *items;
    size_t count;
    size_t capacity;
} Executor;

void executor_init(Executor *executor);
void executor_free(Executor *executor);

int executor_set_number(Executor *executor, const char *name, int number);
int executor_set_string(Executor *executor, const char *name, const char *text);
int executor_print(const Executor *executor, const char *name, int line);

#endif
