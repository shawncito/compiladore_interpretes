#include "executor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *dup_text(const char *src) {
    size_t len = strlen(src);
    char *out = (char *)malloc(len + 1);
    if (!out) {
        return NULL;
    }
    memcpy(out, src, len + 1);
    return out;
}

static int ensure_capacity(Executor *executor) {
    if (executor->count < executor->capacity) {
        return 1;
    }

    size_t new_capacity = executor->capacity == 0 ? 8 : executor->capacity * 2;
    Variable *new_items = (Variable *)realloc(executor->items, new_capacity * sizeof(Variable));
    if (!new_items) {
        return 0;
    }

    executor->items = new_items;
    executor->capacity = new_capacity;
    return 1;
}

static int find_index(const Executor *executor, const char *name) {
    for (size_t i = 0; i < executor->count; i++) {
        if (strcmp(executor->items[i].name, name) == 0) {
            return (int)i;
        }
    }
    return -1;
}

void executor_init(Executor *executor) {
    executor->items = NULL;
    executor->count = 0;
    executor->capacity = 0;
}

void executor_free(Executor *executor) {
    for (size_t i = 0; i < executor->count; i++) {
        free(executor->items[i].name);
        if (executor->items[i].value.type == VALUE_STRING) {
            free(executor->items[i].value.string);
        }
    }
    free(executor->items);
    executor->items = NULL;
    executor->count = 0;
    executor->capacity = 0;
}

static int set_value(Executor *executor, const char *name, Value value) {
    int index = find_index(executor, name);
    if (index >= 0) {
        Variable *existing = &executor->items[index];
        if (existing->value.type == VALUE_STRING) {
            free(existing->value.string);
            existing->value.string = NULL;
        }
        existing->value = value;
        return 1;
    }

    if (!ensure_capacity(executor)) {
        return 0;
    }

    char *name_copy = dup_text(name);
    if (!name_copy) {
        return 0;
    }

    Variable var;
    var.name = name_copy;
    var.value = value;

    executor->items[executor->count++] = var;
    return 1;
}

int executor_set_number(Executor *executor, const char *name, int number) {
    Value value;
    value.type = VALUE_NUMBER;
    value.number = number;
    value.string = NULL;

    return set_value(executor, name, value);
}

int executor_set_string(Executor *executor, const char *name, const char *text) {
    char *copy = dup_text(text);
    if (!copy) {
        return 0;
    }

    Value value;
    value.type = VALUE_STRING;
    value.number = 0;
    value.string = copy;

    if (!set_value(executor, name, value)) {
        free(copy);
        return 0;
    }
    return 1;
}

int executor_print(const Executor *executor, const char *name, int line) {
    int index = find_index(executor, name);
    if (index < 0) {
        fprintf(stderr, "[Linea %d] Error semantico: variable '%s' no declarada.\n", line, name);
        return 0;
    }

    const Variable *var = &executor->items[index];
    if (var->value.type == VALUE_NUMBER) {
        printf("%d\n", var->value.number);
    } else {
        printf("%s\n", var->value.string ? var->value.string : "");
    }

    return 1;
}
