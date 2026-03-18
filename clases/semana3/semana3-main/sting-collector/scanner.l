%{  
#include <stdio.h>

int is_string = 0;
%}

%%

\"  {
    if (is_string == 0) {
        printf("Start of string \n");
        is_string = 1;
    }
    else {
        printf("End of string \n");
        is_string = 0;
    }
}

. {
    if (is_string == 1) {
        printf("Character inside string: %s \n", yytext);
    }
    else {
        if (yytext[0] != '\n' && yytext[0] != '\t' && yytext[0] != ' ') {
            printf("Outside string: %s \n", yytext);
        }
    }    
}

\n {
    if (is_string == 1) {
        printf("Error: line end inside string \n");
        is_string = 0;
    }
}

%%

int yywrap() {
    return 1;
}

int main() {
    yylex();
    return 0;
}
