CC = gcc
# -O0: as medicoes de tempo sao feitas sem otimizacao, como no E5 ao E7.
CFLAGS = -Wall -Wextra -std=c11 -O0

OBJS = main.o menu.o experimento.o acervo_lista.o historico.o triagem.o ordenacao.o busca.o

ENTREGA = E8.zip
FONTES = main.c menu.h menu.c experimento.h experimento.c acervo.h acervo_interno.h \
         acervo_lista.c historico.h historico.c triagem.h triagem.c ordenacao.h ordenacao.c \
         busca.h busca.c Makefile acervo.txt graficos.py README.md \
         ordenacao.csv busca.csv equilibrio.csv figuras/*.png relatorio.pdf \
         relatorio/gera_relatorio.py relatorio/estilo_relatorio.css relatorio/arquitetura.svg

acervo: $(OBJS)
	$(CC) $(CFLAGS) -o acervo $(OBJS)

main.o: main.c acervo.h experimento.h ordenacao.h menu.h
menu.o: menu.c menu.h acervo.h historico.h triagem.h ordenacao.h busca.h experimento.h
experimento.o: experimento.c experimento.h ordenacao.h acervo.h busca.h
acervo_lista.o: acervo_lista.c acervo.h acervo_interno.h
historico.o: historico.c historico.h acervo.h
triagem.o: triagem.c triagem.h acervo.h
ordenacao.o: ordenacao.c ordenacao.h acervo.h acervo_interno.h
busca.o: busca.c busca.h acervo.h acervo_interno.h

.PHONY: experimento graficos relatorio zip clean

# Opcao 10 sem o menu: grava ordenacao.csv, busca.csv e equilibrio.csv.
experimento: acervo
	./acervo --experimento

# G1 a G4 em figuras/ (precisa do matplotlib).
graficos: ordenacao.csv busca.csv
	python3 graficos.py

# relatorio.pdf a partir dos CSV e das figuras (precisa do Chrome).
relatorio: graficos
	python3 relatorio/gera_relatorio.py

zip:
	rm -f $(ENTREGA)
	zip $(ENTREGA) $(FONTES)

clean:
	rm -f acervo *.o
