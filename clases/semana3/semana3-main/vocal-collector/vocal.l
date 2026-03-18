%{
#include <stdio.h>

static int vowel_count = 0;
static int consonant_count = 0;
%}

%option noyywrap

VOWEL      [aeiouAEIOU]
LETTER     [a-zA-Z]
DIGIT      [0-9]
WS         [ \t\r\n]+

%%

{VOWEL}            { vowel_count++; }
{LETTER}           { consonant_count++; }
{DIGIT}            { /* ignorar números */ }
{WS}               { /* ignorar espacios */ }
[^a-zA-Z0-9 \t\r\n]+ { /* ignorar signos de puntuación y otros */ }

%%

int main(void) {
	yylex();
	printf("Vocales: %d\n", vowel_count);
	printf("Consonantes: %d\n", consonant_count);
	return 0;
}
