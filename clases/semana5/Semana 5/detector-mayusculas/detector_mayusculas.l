%{
#include <stdio.h>
#include <ctype.h>
%}

%option noyywrap

%%
^[A-Z][a-zA-Z]* {
    printf("Palabra reservada/importante: %s\n", yytext);
}
[ \t]+[A-Z][a-zA-Z]* {
    char *p = yytext;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    printf("Palabra reservada/importante: %s\n", p);
}
.|\n {
    ECHO;
}
%%

int main() {
    yylex();
    return 0;
}
