#GHEORGHITA Andrei - grupa 313 CA
CC=gcc

CFLAGS=-Wall -Wextra -std=c99

TARGETS=tema1

build: $(TARGETS)

tema1: tema1.c 
	$(CC) $(CFLAGS) tema1.c -o tema1

run: tema1
	./$(TARGETS)

pack:
	zip -FSr Gheorghita_Andrei_313CA_Tema1.zip README Makefile *.c *.h

clean:
	rm -f $(TARGETS)

.PHONY: pack clean