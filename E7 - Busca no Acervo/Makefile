CC = gcc
# -O0: a medicao de tempo e feita sem otimizacao do compilador, como no E5 e no E6.
CFLAGS = -Wall -Wextra -std=c11 -O0
# -lm: log2() e ceil().
LDLIBS = -lm

OBJS = main.o busca.o menu.o acervo_lista.o historico.o triagem.o ordenacao.o \
       bateria.o comparacao.o

# Arquivos da entrega (make zip).
ENTREGA = E7.zip
FONTES = busca.h busca.c main.c menu.h menu.c acervo.h acervo_interno.h acervo_lista.c \
         ordenacao.h ordenacao.c historico.h historico.c triagem.h triagem.c \
         bateria.h bateria.c comparacao.h comparacao.c Makefile acervo.txt README.md

acervo: $(OBJS)
	$(CC) $(CFLAGS) -o acervo $(OBJS) $(LDLIBS)

main.o: main.c acervo.h ordenacao.h busca.h menu.h
	$(CC) $(CFLAGS) -c main.c

busca.o: busca.c busca.h acervo.h acervo_interno.h
	$(CC) $(CFLAGS) -c busca.c

menu.o: menu.c menu.h acervo.h historico.h triagem.h ordenacao.h bateria.h comparacao.h
	$(CC) $(CFLAGS) -c menu.c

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

comparacao.o: comparacao.c comparacao.h bateria.h ordenacao.h acervo.h
	$(CC) $(CFLAGS) -c comparacao.c

.PHONY: menu bateria compara valida zip clean

# Programa do E6 (menu.c).
menu: acervo
	./acervo --menu

bateria: acervo
	./acervo --bateria

compara: acervo
	./acervo --compara

valida: acervo
	./acervo --valida

zip: $(FONTES)
	rm -f $(ENTREGA)
	zip $(ENTREGA) $(FONTES)

clean:
	rm -f acervo *.o
