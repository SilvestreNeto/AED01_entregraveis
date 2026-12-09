/* ordenacao.h -- E5 - Mergesort sobre o acervo. */
#ifndef ORDENACAO_H
#define ORDENACAO_H

#include <stddef.h>
#include "acervo.h"

typedef enum
{
    CRIT_ID,
    CRIT_NOME,
    CRIT_ANO,
    CRIT_VALOR
} Criterio;

#define CRITERIO_QTD 4

#define ORDENA_OK 0
#define ORDENA_ERRO_PONTEIRO -1
#define ORDENA_ERRO_MEMORIA -2

typedef struct
{
    long long comparacoes;   /* C(n): comparacoes entre chaves de registros */
    long long movimentacoes; /* M(n): copias de um Registro inteiro */
    long long religacoes;    /* ponteiros reescritos (so o merge da lista) */
    size_t memoria_aux;      /* bytes alocados alem do proprio acervo */
    double tempo_ms;         /* tempo de CPU medido com clock() */
    int erro;                /* ORDENA_OK ou um codigo de erro */
} Metricas;

/* Funcao de comparacao unica, usada por todos os metodos.
 * Devolve <0, 0 ou >0, como strcmp. */
int ordena_compara(const Registro *x, const Registro *y, Criterio c);

const char *criterio_nome(Criterio c);

Metricas acervo_ordena_selecao(Acervo *a, Criterio c);
Metricas acervo_ordena_bolha(Acervo *a, Criterio c);
Metricas acervo_ordena_insercao(Acervo *a, Criterio c);
Metricas acervo_ordena_merge(Acervo *a, Criterio c);

/* Desafio opcional: mergesort que so religa ponteiros, sem vetor auxiliar. */
Metricas acervo_ordena_merge_lista(Acervo *a, Criterio c);

/* 1 se o acervo esta em ordem nao decrescente pelo criterio. Nao conta C(n). */
int acervo_esta_ordenado(const Acervo *a, Criterio c);

#endif
