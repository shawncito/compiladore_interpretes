%{
#include <stdio.h>
%}

%option noyywrap

%%
(0[1-9]|[12][0-9]|3[01])\/(0[1-9]|1[0-2])\/[0-9]{4} {
    int d, m, y;
    int maxd = 31;
    sscanf(yytext, "%d/%d/%d", &d, &m, &y);

    switch (m) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            maxd = 31;
            break;
        case 4: case 6: case 9: case 11:
            maxd = 30;
            break;
        case 2:
            maxd = ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 29 : 28;
            break;
        default:
            maxd = 0;
            break;
    }

    if (d <= maxd) {
        printf("Fecha valida: %s\n", yytext);
    } else {
        printf("Fecha invalida: %s\n", yytext);
    }
}
.|\n {
    ECHO;
}
%%

int main() {
    yylex();
    return 0;
}
