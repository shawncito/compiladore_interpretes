#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    Lexer *lexer;
    Executor *executor;
    Token current;
    int had_error;
} Parser;

static char *dup_text(const char *text) {
    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (!copy) {
        return NULL;
    }
    memcpy(copy, text, len + 1);
    return copy;
}

static void advance(Parser *parser) {
    token_free(&parser->current);
    parser->current = lexer_next_token(parser->lexer);
}

static void parser_error(Parser *parser, const char *message) {
    fprintf(stderr, "[Linea %d] Error de sintaxis: %s\n", parser->current.line, message);
    parser->had_error = 1;
}

static int consume(Parser *parser, TokenType expected, const char *error_msg) {
    if (parser->current.type != expected) {
        parser_error(parser, error_msg);
        return 0;
    }
    advance(parser);
    return 1;
}

static int parse_declaration(Parser *parser) {
    if (!consume(parser, TOKEN_KEYWORD, "Se esperaba 'pura_vida'.")) {
        return 0;
    }

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_error(parser, "Se esperaba un identificador despues de 'pura_vida'.");
        return 0;
    }

    char *name = dup_text(parser->current.lexeme);
    if (!name) {
        fprintf(stderr, "[Linea %d] Error interno: memoria insuficiente.\n", parser->current.line);
        parser->had_error = 1;
        return 0;
    }
    advance(parser);

    if (!consume(parser, TOKEN_EQUALS, "Se esperaba '=' en la declaracion.")) {
        free(name);
        return 0;
    }

    if (parser->current.type == TOKEN_NUMBER) {
        int value = atoi(parser->current.lexeme);
        if (!executor_set_number(parser->executor, name, value)) {
            fprintf(stderr, "[Linea %d] Error interno: no se pudo guardar la variable.\n", parser->current.line);
            parser->had_error = 1;
            free(name);
            return 0;
        }
        free(name);
        advance(parser);
        return 1;
    }

    if (parser->current.type == TOKEN_STRING) {
        if (!executor_set_string(parser->executor, name, parser->current.lexeme)) {
            fprintf(stderr, "[Linea %d] Error interno: no se pudo guardar la variable.\n", parser->current.line);
            parser->had_error = 1;
            free(name);
            return 0;
        }
        free(name);
        advance(parser);
        return 1;
    }

    free(name);
    parser_error(parser, "Se esperaba un literal (numero o texto).");
    return 0;
}

static int parse_print(Parser *parser) {
    if (!consume(parser, TOKEN_PRINT, "Se esperaba 'diay'.")) {
        return 0;
    }

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_error(parser, "Se esperaba un identificador despues de 'diay'.");
        return 0;
    }

    char *name = dup_text(parser->current.lexeme);
    if (!name) {
        fprintf(stderr, "[Linea %d] Error interno: memoria insuficiente.\n", parser->current.line);
        parser->had_error = 1;
        return 0;
    }
    int line = parser->current.line;
    advance(parser);

    if (!executor_print(parser->executor, name, line)) {
        parser->had_error = 1;
        free(name);
        return 0;
    }

    free(name);

    return 1;
}

static int parse_statement(Parser *parser) {
    if (parser->current.type == TOKEN_NEWLINE) {
        advance(parser);
        return 1;
    }

    if (parser->current.type == TOKEN_COMMENT) {
        advance(parser);
        return 1;
    }

    if (parser->current.type == TOKEN_KEYWORD) {
        if (!parse_declaration(parser)) {
            return 0;
        }
    } else if (parser->current.type == TOKEN_PRINT) {
        if (!parse_print(parser)) {
            return 0;
        }
    } else if (parser->current.type == TOKEN_ERROR) {
        parser_error(parser, parser->current.lexeme);
        return 0;
    } else if (parser->current.type == TOKEN_EOF) {
        return 1;
    } else {
        parser_error(parser, "Sentencia no valida.");
        return 0;
    }

    if (parser->current.type == TOKEN_NEWLINE) {
        advance(parser);
    } else if (parser->current.type != TOKEN_EOF && parser->current.type != TOKEN_COMMENT) {
        parser_error(parser, "Se esperaba fin de linea despues de la sentencia.");
        return 0;
    }

    return 1;
}

int parser_parse(Lexer *lexer, Executor *executor) {
    Parser parser;
    parser.lexer = lexer;
    parser.executor = executor;
    parser.had_error = 0;
    parser.current = lexer_next_token(lexer);

    while (parser.current.type != TOKEN_EOF && !parser.had_error) {
        if (!parse_statement(&parser)) {
            break;
        }
    }

    token_free(&parser.current);
    return parser.had_error ? 1 : 0;
}
