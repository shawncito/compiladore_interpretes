#include "executor.h"
#include "lexer.h"
#include "parser.h"

#include <stdio.h>
#include <stdlib.h>

static char *read_file(const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) {
        return NULL;
    }

    if (fseek(file, 0L, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }

    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        return NULL;
    }

    rewind(file);

    char *buffer = (char *)malloc((size_t)size + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }

    size_t read_count = fread(buffer, 1, (size_t)size, file);
    buffer[read_count] = '\0';
    fclose(file);
    return buffer;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <archivo.pv>\n", argv[0]);
        return 1;
    }

    char *source = read_file(argv[1]);
    if (!source) {
        fprintf(stderr, "No se pudo leer el archivo: %s\n", argv[1]);
        return 1;
    }

    Lexer lexer;
    lexer_init(&lexer, source);

    Executor executor;
    executor_init(&executor);

    int status = parser_parse(&lexer, &executor);

    executor_free(&executor);
    free(source);
    return status;
}
