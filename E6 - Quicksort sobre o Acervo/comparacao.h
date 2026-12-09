/* comparacao.h -- E6 - Quicksort sobre o acervo. */
#ifndef COMPARACAO_H
#define COMPARACAO_H

#include "ordenacao.h"

#define COMPARACAO_N 5000
#define COMPARACAO_CRITERIO CRIT_NOME /* o mesmo da medicao do E5 */

/* Opcao 11: tabela mergesort x quicksort A x quicksort B. Devolve 0 se ok. */
int comparacao_executa(const char *arquivo, Criterio c);

/* Opcao 12: testes do quicksort (4 criterios e pior caso). Devolve 0 se ok. */
int comparacao_valida(const char *arquivo);

#endif
