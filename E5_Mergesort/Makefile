CC = gcc
# -O0: a medicao de tempo do E5 e feita sem otimizacao do compilador.
CFLAGS = -Wall -Wextra -std=c11 -O0

OBJS = main.o acervo_lista.o historico.o triagem.o ordenacao.o bateria.o

acervo: $(OBJS)
	$(CC) $(CFLAGS) -o acervo $(OBJS)

main.o: main.c acervo.h historico.h triagem.h ordenacao.h bateria.h
	$(CC) $(CFLAGS) -c main.c

acervo_lista.o: acervo_lista.c acervo.h acervo_interno.h
	$(CC) $(CFLAGS) -c acervo_lista.c

historico.o: historico.c historico.h acervo.h
	$(CC) $(CFLAGS) -c historico.c

triagem.o: triagem.c triagem.h acervo.h
	$(CC) $(CFLAGS) -c triagem.c

ordenacao.o: ordenacao.c ordenacao.h acervo.h acervo_interno.h
	$(CC) $(CFLAGS) -c ordenacao.c

bateria.o: bateria.c bateria.h ordenacao.h acervo.h
	$(CC) $(CFLAGS) -c bateria.c

.PHONY: bateria clean
bateria: acervo
	./acervo --bateria

clean:
	rm -f acervo *.o
