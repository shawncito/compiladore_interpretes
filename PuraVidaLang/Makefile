CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
TARGET = puraVida
SRC = src/main.c src/lexer.c src/parser.c src/executor.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) examples/ejemplo1.pv

test-ok: $(TARGET)
	./$(TARGET) examples/ok_basico.pv

test-semantic: $(TARGET)
	./$(TARGET) examples/error_no_declarada.pv

test-syntax: $(TARGET)
	./$(TARGET) examples/error_sintaxis.pv

clean:
	rm -f $(TARGET)

.PHONY: all run test-ok test-semantic test-syntax clean
