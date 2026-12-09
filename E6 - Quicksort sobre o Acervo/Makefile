CC = gcc
# -O0: a medicao de tempo do E5 e do E6 e feita sem otimizacao do compilador.
CFLAGS = -Wall -Wextra -std=c11 -O0
# -lm: log2() das referencias n*log2(n) da comparacao do E6.
LDLIBS = -lm

OBJS = main.o acervo_lista.o historico.o triagem.o ordenacao.o bateria.o comparacao.o

# Arquivos da entrega (make zip).
ENTREGA = E6.zip
FONTES = acervo.h acervo_interno.h acervo_lista.c historico.h historico.c \
         triagem.h triagem.c ordenacao.h ordenacao.c bateria.h bateria.c \
         comparacao.h comparacao.c main.c Makefile acervo.txt README.md

acervo: $(OBJS)
	$(CC) $(CFLAGS) -o acervo $(OBJS) $(LDLIBS)

main.o: main.c acervo.h historico.h triagem.h ordenacao.h bateria.h comparacao.h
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

comparacao.o: comparacao.c comparacao.h bateria.h ordenacao.h acervo.h
	$(CC) $(CFLAGS) -c comparacao.c

.PHONY: bateria compara valida zip clean
bateria: acervo
	./acervo --bateria

# E6: tabela mergesort x quicksort (opcao 11 do menu), criterio nome.
compara: acervo
	./acervo --compara

# E6: validacao do quicksort (opcao 12 do menu).
valida: acervo
	./acervo --valida

zip: $(FONTES)
	rm -f $(ENTREGA)
	zip $(ENTREGA) $(FONTES)

clean:
	rm -f acervo *.o
