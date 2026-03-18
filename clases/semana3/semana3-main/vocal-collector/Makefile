compile-lex:
	flex ./vocal.l

compile: compile-lex
	gcc lex.yy.c -o vocal_collector -lfl

run: compile
	./vocal_collector