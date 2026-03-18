#ifndef PARSER_H
#define PARSER_H

#include "executor.h"
#include "lexer.h"

int parser_parse(Lexer *lexer, Executor *executor);

#endif
