/* experimento.h -- E8 - Sistema integrado. */
#ifndef EXPERIMENTO_H
#define EXPERIMENTO_H

#include "ordenacao.h"

/* Campo numerico usado nas medicoes de ordenacao (campo numerico 2). */
#define EXPERIMENTO_CRITERIO CRIT_VALOR

/* Estrategia de pivo do quicksort nas medicoes (B do E6). */
#define EXPERIMENTO_PIVO PIVO_MEDIANA3

/* Cada ordenacao roda esse numero de vezes; o CSV guarda o menor tempo. */
#define EXPERIMENTO_REPETICOES 5

#define EXPERIMENTO_CSV_ORDENACAO "ordenacao.csv"
#define EXPERIMENTO_CSV_BUSCA "busca.csv"
#define EXPERIMENTO_CSV_EQUILIBRIO "equilibrio.csv"

/* Le o arquivo de novo (nao usa o acervo do menu) e, para n = 1000, 2000,
 * 3000, 4000 e 5000 (os n primeiros registros, na ordem do arquivo):
 *   - ordena com os cinco metodos pelo EXPERIMENTO_CRITERIO;
 *   - mede a media de acessos das buscas sequencial e binaria por nome,
 *     com nomes presentes e ausentes (os mesmos lotes do E7).
 * Grava ordenacao.csv, busca.csv e equilibrio.csv na pasta atual.
 * Devolve 0 se tudo conferiu e os arquivos foram gravados. */
int experimento_executa(const char *arquivo);

#endif
