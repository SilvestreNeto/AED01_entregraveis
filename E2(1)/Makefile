CC = gcc
CFLAGS = -Wall -Wextra -std=c11

acervo: main.o acervo_lista.o
	$(CC) $(CFLAGS) -o acervo main.o acervo_lista.o

main.o: main.c acervo.h
	$(CC) $(CFLAGS) -c main.c

acervo_lista.o: acervo_lista.c acervo.h
	$(CC) $(CFLAGS) -c acervo_lista.c

.PHONY: clean
clean:
	rm -f acervo *.o
