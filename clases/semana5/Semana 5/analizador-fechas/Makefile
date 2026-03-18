compile-lex:
	flex ./analizador_fechas.l

compile: compile-lex
	gcc lex.yy.c -o analizador_fechas -lfl

run: compile
	./analizador_fechas
