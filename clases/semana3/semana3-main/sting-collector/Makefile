compile-lex:
	flex ./scanner.l

compile: compile-lex
	gcc lex.yy.c -o scanner -lfl

run: compile
	./scanner