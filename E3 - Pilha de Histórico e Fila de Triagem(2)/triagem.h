/* triagem.h -- E3 - Pilha de Histórico e Fila de Triagem. */
#ifndef TRIAGEM_H
#define TRIAGEM_H

#include "acervo.h"

#define TRIAGEM_OK 0
#define TRIAGEM_ERRO_PONTEIRO -1
#define TRIAGEM_ERRO_MEMORIA -2
#define TRIAGEM_VAZIA -3

typedef struct triagem Triagem;

Triagem *triagem_cria(void);
void triagem_destroi(Triagem *t);
int triagem_enfileira(Triagem *t, Registro r);
int triagem_desenfileira(Triagem *t, Registro *saida);
const Registro *triagem_frente(const Triagem *t);
int triagem_tamanho(const Triagem *t);
int triagem_vazia(const Triagem *t);
long triagem_nos_vivos(void);

#endif