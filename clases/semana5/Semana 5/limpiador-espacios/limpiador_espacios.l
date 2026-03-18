%{
#include <stdio.h>
%}

%option noyywrap

%%
[ \t]+ {
    printf(" ");
}
.|\n {
    ECHO;
}
%%

int main() {
    yylex();
    return 0;
}
