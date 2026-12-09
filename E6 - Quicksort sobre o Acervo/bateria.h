/* bateria.h -- E6 - Quicksort sobre o acervo. */
#ifndef BATERIA_H
#define BATERIA_H

#include "ordenacao.h"

#define BATERIA_SEMENTE 2026u

/* Roda a bateria completa sobre o arquivo e imprime as tabelas em Markdown.
 * Devolve 0 se todas as ordenacoes conferiram, 1 caso contrario. */
int bateria_executa(const char *arquivo, Criterio c);

/* E6: le o arquivo e coloca em base os n primeiros registros ja embaralhados
 * (mesma ordem das medicoes do E5). Devolve 0 se deu certo. */
int bateria_carrega_base(const char *arquivo, Registro *base, int n);

/* E6: cria um acervo com os n registros de v, na mesma ordem. */
Acervo *bateria_monta_acervo(const Registro *v, int n);

#endif
