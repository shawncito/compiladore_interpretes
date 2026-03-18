%{
#include <stdio.h>
#include <stdlib.h>
#include "symbols.h"
int yylex();
void yyerror(const char *s);
extern FILE *yyin;

%}

/*Define the yylval structure*/
%union {
    int    i_val;
    int    n_val;
    double d_val;
    char   c_val;
    int    b_val;
    char  *s_val;
    int    type_enum;
    struct SymbolEntry *entry;
}

%token VAR
%token INT_TYPE
%token DOUBLE_TYPE CHAR_TYPE BOOL_TYPE STRING_TYPE
%token  COLON SEMICOLON LBRACKET RBRACKET ASSIGN

/*Type definitions for TOKEN*/
%token <entry> IDENTIFIER
%token <i_val> INT_LITERAL
%token <n_val> NUMBER
%token <d_val> DOUBLE_LITERAL
%token <c_val> CHAR_LITERAL
%token <b_val> BOOL_LITERAL
%token <s_val> STRING_LITERAL

/*Defining types into the parser*/
%type <n_val> expression

%%
program:
        program statement
        | /**/
        ;
statement:  variable_definition SEMICOLON;

expression:
    NUMBER      { $$ = $1; }
    | INT_LITERAL { $$= (int) $1; }
    ;

variable_definition:
    VAR COLON LBRACKET INT_TYPE RBRACKET IDENTIFIER ASSIGN expression {
        $6->data_type = TYPE_INT;
        $6->i_value   = (int)$8;
        printf("ASSIGN Value> ID:%s  TYPE: INT  VALUE:%d\n", $6->identifier, $6->i_value);
    }
    | VAR COLON LBRACKET DOUBLE_TYPE RBRACKET IDENTIFIER ASSIGN DOUBLE_LITERAL {
        $6->data_type = TYPE_DOUBLE;
        $6->d_value   = $8;
        printf("ASSIGN Value> ID:%s  TYPE: DOUBLE  VALUE:%f\n", $6->identifier, $6->d_value);
    }
    | VAR COLON LBRACKET CHAR_TYPE RBRACKET IDENTIFIER ASSIGN CHAR_LITERAL {
        $6->data_type = TYPE_CHAR;
        $6->c_value   = $8;
        printf("ASSIGN Value> ID:%s  TYPE: CHAR  VALUE:%c\n", $6->identifier, $6->c_value);
    }
    | VAR COLON LBRACKET BOOL_TYPE RBRACKET IDENTIFIER ASSIGN BOOL_LITERAL {
        $6->data_type = TYPE_BOOL;
        /* Boolean se representa como numero: 1 = true, 0 = false */
        $6->b_value   = $8;
        printf("ASSIGN Value> ID:%s  TYPE: BOOL  VALUE:%d\n", $6->identifier, $6->b_value);
    }
    | VAR COLON LBRACKET STRING_TYPE RBRACKET IDENTIFIER ASSIGN STRING_LITERAL {
        $6->data_type = TYPE_STRING;
        /* STRING_LITERAL fue creado con strdup() en el lexer              */
        /* char *s = strdup("...") -> Heap (internal) -> needs free()      */
        $6->s_value   = $8;
        printf("ASSIGN Value> ID:%s  TYPE: STRING  VALUE:%s\n", $6->identifier, $6->s_value);
        /* El string esta en el heap -> liberacion obligatoria con free()  */
        free($6->s_value);
        $6->s_value = NULL;
    }
    ;

%%

/* Error handler */
void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

/*Main  Function*/
int main(int argc, char **argv) {
    if (argc > 1) {
        FILE *file = fopen(argv[1], "r");
        if (!file) {
            fprintf(stderr, "Could not open %s\n", argv[1]);
            return 1;
        }
        extern FILE *yyin;
        yyin = file;
    }

    int result = yyparse();

    if (result == 0) {
        printf("Parse Successful!\n");
    }

    return result;
}
