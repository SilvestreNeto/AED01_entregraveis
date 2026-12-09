/* historico.c -- E3 - Pilha de Histórico e Fila de Triagem. */

#include <stdlib.h>
#include "historico.h"

typedef struct no_hist
{
    Operacao op;
    struct no_hist *abaixo;
} NoHist;

struct historico
{
    NoHist *topo;
    int tamanho;
};

static long nos_vivos = 0;

Historico *historico_cria(void)
{
    Historico *h = malloc(sizeof(Historico));
    if (h == NULL)
    {
        return NULL;
    }
    h->topo = NULL;
    h->tamanho = 0;
    return h;
}

void historico_destroi(Historico *h)
{
    if (h == NULL)
    {
        return;
    }
    NoHist *atual = h->topo;
    while (atual != NULL)
    {
        NoHist *abaixo = atual->abaixo;
        free(atual);
        nos_vivos--;
        atual = abaixo;
    }
    free(h);
}

long historico_nos_vivos(void)
{
    return nos_vivos;
}

int historico_tamanho(const Historico *h)
{
    if (h == NULL)
    {
        return HISTORICO_ERRO_PONTEIRO;
    }
    return h->tamanho;
}

int historico_vazio(const Historico *h)
{
    return h == NULL || h->topo == NULL;
}

int historico_registra(Historico *h, Operacao op)
{
    if (h == NULL)
    {
        return HISTORICO_ERRO_PONTEIRO;
    }
    NoHist *novo = malloc(sizeof(NoHist));
    if (novo == NULL)
    {
        return HISTORICO_ERRO_MEMORIA;
    }
    novo->op = op;
    novo->abaixo = h->topo;
    h->topo = novo;
    h->tamanho++;
    nos_vivos++;
    return HISTORICO_OK;
}

int historico_desfaz(Historico *h, Acervo *a)
{
    if (h == NULL || a == NULL)
    {
        return HISTORICO_ERRO_PONTEIRO;
    }
    if (h->topo == NULL)
    {
        return HISTORICO_VAZIO;
    }

    NoHist *topo = h->topo;
    int ret;
    switch (topo->op.tipo)
    {
    case OP_INSERCAO:
        ret = acervo_remove_id(a, topo->op.reg.id);
        break;
    case OP_REMOCAO:
        ret = acervo_insere(a, topo->op.reg);
        break;
    case OP_ALTERACAO:
        ret = acervo_altera(a, topo->op.reg);
        break;
    default:
        return HISTORICO_ERRO_ACERVO;
    }
    if (ret != ACERVO_OK)
    {
        return HISTORICO_ERRO_ACERVO;
    }

    h->topo = topo->abaixo;
    free(topo);
    nos_vivos--;
    h->tamanho--;
    return HISTORICO_OK;
}