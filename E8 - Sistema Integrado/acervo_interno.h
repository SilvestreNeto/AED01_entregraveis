/* acervo_interno.h -- E8 - Sistema integrado.
 *
 * Estrutura interna da lista encadeada. So e incluido por acervo_lista.c,
 * por ordenacao.c, que precisa percorrer e religar os nos para ordenar o
 * acervo de verdade, e por busca.c, que percorre os nos na sequencial. O
 * resto do programa enxerga apenas o tipo opaco Acervo.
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
    No **indice; /* E7: indice[k] aponta para o no da posicao k (ou NULL) */
};

/* E7: apaga o indice quando a lista muda. */
void acervo_descarta_indice(Acervo *a);

#endif
