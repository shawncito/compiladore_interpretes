compile-lex:
	flex ./validador_ips.l

compile: compile-lex
	gcc lex.yy.c -o validador_ips -lfl

run: compile
	./validador_ips
