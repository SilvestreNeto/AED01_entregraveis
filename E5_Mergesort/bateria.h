/* bateria.h -- E5 - Mergesort sobre o acervo. */
#ifndef BATERIA_H
#define BATERIA_H

#include "ordenacao.h"

#define BATERIA_SEMENTE 2026u

/* Roda a bateria completa sobre o arquivo e imprime as tabelas em Markdown.
 * Devolve 0 se todas as ordenacoes conferiram, 1 caso contrario. */
int bateria_executa(const char *arquivo, Criterio c);

#endif
