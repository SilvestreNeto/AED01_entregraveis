/* busca.h -- E8 - Sistema integrado. */
#ifndef BUSCA_H
#define BUSCA_H

#include "acervo.h"

typedef struct
{
    int posicao;  /* -1 se nao achou */
    long acessos; /* quantos strcmp a busca fez */
} ResultadoBusca;

ResultadoBusca acervo_busca_sequencial(const Acervo *a, const char *nome);

/* So funciona com o acervo ja ordenado por nome. */
ResultadoBusca acervo_busca_binaria(const Acervo *a, const char *nome);

#endif
