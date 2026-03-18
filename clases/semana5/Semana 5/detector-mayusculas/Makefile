compile-lex:
	flex ./detector_mayusculas.l

compile: compile-lex
	gcc lex.yy.c -o detector_mayusculas -lfl

run: compile
	./detector_mayusculas
