/* triagem.c -- E3 - Pilha de Histórico e Fila de Triagem. */

#include <stdlib.h>
#include "triagem.h"

typedef struct no_tri
{
    Registro reg;
    struct no_tri *prox;
} NoTri;

struct triagem
{
    NoTri *frente;
    NoTri *fim;
    int tamanho;
};

static long nos_vivos = 0;

Triagem *triagem_cria(void)
{
    Triagem *t = malloc(sizeof(Triagem));
    if (t == NULL)
    {
        return NULL;
    }
    t->frente = NULL;
    t->fim = NULL;
    t->tamanho = 0;
    return t;
}

void triagem_destroi(Triagem *t)
{
    if (t == NULL)
    {
        return;
    }
    NoTri *atual = t->frente;
    while (atual != NULL)
    {
        NoTri *proximo = atual->prox;
        free(atual);
        nos_vivos--;
        atual = proximo;
    }
    free(t);
}

long triagem_nos_vivos(void)
{
    return nos_vivos;
}

int triagem_tamanho(const Triagem *t)
{
    if (t == NULL)
    {
        return TRIAGEM_ERRO_PONTEIRO;
    }
    return t->tamanho;
}

int triagem_vazia(const Triagem *t)
{
    return t == NULL || t->frente == NULL;
}

int triagem_enfileira(Triagem *t, Registro r)
{
    if (t == NULL)
    {
        return TRIAGEM_ERRO_PONTEIRO;
    }
    NoTri *novo = malloc(sizeof(NoTri));
    if (novo == NULL)
    {
        return TRIAGEM_ERRO_MEMORIA;
    }
    novo->reg = r;
    novo->prox = NULL;
    if (t->fim == NULL)
    {
        t->frente = novo;
    }
    else
    {
        t->fim->prox = novo;
    }
    t->fim = novo;
    t->tamanho++;
    nos_vivos++;
    return TRIAGEM_OK;
}

int triagem_desenfileira(Triagem *t, Registro *saida)
{
    if (t == NULL || saida == NULL)
    {
        return TRIAGEM_ERRO_PONTEIRO;
    }
    if (t->frente == NULL)
    {
        return TRIAGEM_VAZIA;
    }
    NoTri *primeiro = t->frente;
    *saida = primeiro->reg;
    t->frente = primeiro->prox;
    if (t->frente == NULL)
    {
        t->fim = NULL;
    }
    free(primeiro);
    nos_vivos--;
    t->tamanho--;
    return TRIAGEM_OK;
}

const Registro *triagem_frente(const Triagem *t)
{
    if (t == NULL || t->frente == NULL)
    {
        return NULL;
    }
    return &t->frente->reg;
}