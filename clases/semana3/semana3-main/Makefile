lex-compile:
	flex ./lexer.l

compile: lex-compile
	gcc lex.yy.c -o lexer -lfl