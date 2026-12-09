/* historico.h -- E3 - Pilha de Histórico e Fila de Triagem. */
#ifndef HISTORICO_H
#define HISTORICO_H

#include "acervo.h"

#define HISTORICO_OK 0
#define HISTORICO_ERRO_PONTEIRO -1
#define HISTORICO_ERRO_MEMORIA -2
#define HISTORICO_VAZIO -3
#define HISTORICO_ERRO_ACERVO -4

typedef enum
{
    OP_INSERCAO,
    OP_REMOCAO,
    OP_ALTERACAO
} TipoOperacao;

typedef struct
{
    TipoOperacao tipo;
    Registro reg;
} Operacao;

typedef struct historico Historico;

Historico *historico_cria(void);
void historico_destroi(Historico *h);
int historico_registra(Historico *h, Operacao op);
int historico_desfaz(Historico *h, Acervo *a);
int historico_tamanho(const Historico *h);
int historico_vazio(const Historico *h);
long historico_nos_vivos(void);

#endif