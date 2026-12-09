CC = gcc
CFLAGS = -Wall -Wextra -std=c11

acervo: main.o acervo_lista.o historico.o triagem.o
	$(CC) $(CFLAGS) -o acervo main.o acervo_lista.o historico.o triagem.o

main.o: main.c acervo.h historico.h triagem.h
	$(CC) $(CFLAGS) -c main.c

acervo_lista.o: acervo_lista.c acervo.h
	$(CC) $(CFLAGS) -c acervo_lista.c

historico.o: historico.c historico.h acervo.h
	$(CC) $(CFLAGS) -c historico.c

triagem.o: triagem.c triagem.h acervo.h
	$(CC) $(CFLAGS) -c triagem.c

.PHONY: clean
clean:
	rm -f acervo *.o