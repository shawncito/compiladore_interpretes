compile-lex:
	flex ./extractor_enlaces.l

compile: compile-lex
	gcc lex.yy.c -o extractor_enlaces -lfl

run: compile
	./extractor_enlaces
