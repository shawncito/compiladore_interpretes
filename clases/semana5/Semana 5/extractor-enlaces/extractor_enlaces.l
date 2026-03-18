%{
#include <stdio.h>
%}

%option noyywrap

%%
\[[^\]\n]+\]\([^)]+\) {
    printf("Enlace: %s\n", yytext);
}
.|\n {
    ECHO;
}
%%

int main() {
    yylex();
    return 0;
}
