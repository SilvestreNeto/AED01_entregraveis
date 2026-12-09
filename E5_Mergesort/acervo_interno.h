/* acervo_interno.h -- E5 - Mergesort sobre o acervo.
 *
 * Estrutura interna da lista encadeada. So e incluido por acervo_lista.c e
 * por ordenacao.c, que precisa percorrer e religar os nos para ordenar o
 * acervo de verdade. O resto do programa enxerga apenas o tipo opaco Acervo.
 */
#ifndef ACERVO_INTERNO_H
#define ACERVO_INTERNO_H

#include "acervo.h"

typedef struct no
{
    Registro reg;
    struct no *prox;
    struct no *ant; /* usado pela insercao, que anda para tras */
} No;

struct acervo
{
    No *inicio;
    No *fim;
    int tamanho;
};

#endif
