compile-lex:
	flex ./limpiador_espacios.l

compile: compile-lex
	gcc lex.yy.c -o limpiador_espacios -lfl

run: compile
	./limpiador_espacios
