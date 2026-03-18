%{
    /*Lexer Basico */
%}

%%

[\n\t ]+ { /* Ignorar espacios en blanco */ }
go        { printf("%s : this is a verb\n", yytext); }
[a-zA-Z]+ { printf("%s : this is not a verb\n", yytext); }

%%

int main() {
    yylex();
    return 0;
}