/* bateria.c -- E6 - Quicksort sobre o acervo.
 *
 * Mede C(n), M(n) e tempo para n = 625, 1250, 2500 e 5000 e imprime as
 * tabelas do README do E5. O arquivo esta em ordem crescente de id, entao os
 * registros sao embaralhados (Fisher-Yates, semente fixa) antes do recorte:
 * o recorte de n e sempre os n primeiros registros da base embaralhada.
 *
 * No E6 so tiramos o static de duas funcoes para usar na comparacao.
 */

#include <stdio.h>
#include <stdlib.h>
#include "bateria.h"

#define QTD_TAMANHOS 4
static const int TAMANHOS[QTD_TAMANHOS] = {625, 1250, 2500, 5000};

typedef Metricas (*FuncOrdena)(Acervo *, Criterio);

typedef struct
{
    const char *nome;
    FuncOrdena f;
} Metodo;

/* Os tres metodos da tabela principal. */
static const Metodo PRINCIPAIS[] = {
    {"insercao", acervo_ordena_insercao},
    {"selecao", acervo_ordena_selecao},
    {"merge", acervo_ordena_merge},
};
#define QTD_PRINCIPAIS 3

/* Todos os metodos, para a tabela de cenarios. */
static const Metodo TODOS[] = {
    {"insercao", acervo_ordena_insercao},
    {"selecao", acervo_ordena_selecao},
    {"bolha", acervo_ordena_bolha},
    {"merge", acervo_ordena_merge},
    {"merge na lista", acervo_ordena_merge_lista},
};
#define QTD_TODOS 5

typedef enum
{
    CEN_ALEATORIO,
    CEN_ORDENADO,
    CEN_INVERSO
} Cenario;

static const char *NOME_CENARIO[] = {"aleatoria", "ja ordenada", "inversa"};

/* xorshift32: gerador proprio para o embaralhamento ser igual em qualquer
 * maquina, ao contrario de rand(). */
static unsigned int proximo_aleatorio(unsigned int *estado)
{
    unsigned int x = *estado;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *estado = x;
    return x;
}

static void embaralha(Registro *v, int n, unsigned int semente)
{
    unsigned int estado = semente;
    for (int i = n - 1; i > 0; i--)
    {
        int j = (int)(proximo_aleatorio(&estado) % (unsigned int)(i + 1));
        Registro tmp = v[i];
        v[i] = v[j];
        v[j] = tmp;
    }
}

Acervo *bateria_monta_acervo(const Registro *v, int n)
{
    Acervo *a = acervo_cria();
    if (a == NULL)
    {
        return NULL;
    }
    for (int i = 0; i < n; i++)
    {
        if (acervo_insere(a, v[i]) != ACERVO_OK)
        {
            acervo_destroi(a);
            return NULL;
        }
    }
    return a;
}

/* Prepara em entrada[0..n) o recorte de n registros no cenario pedido. */
static int prepara_entrada(const Registro *base, int n, Cenario cen, Criterio c,
                           Registro *entrada)
{
    for (int i = 0; i < n; i++)
    {
        entrada[i] = base[i];
    }
    if (cen == CEN_ALEATORIO)
    {
        return 1;
    }
    Acervo *a = bateria_monta_acervo(entrada, n);
    if (a == NULL)
    {
        return 0;
    }
    Metricas m = acervo_ordena_merge(a, c);
    acervo_exporta(a, entrada, n);
    acervo_destroi(a);
    if (m.erro != ORDENA_OK)
    {
        return 0;
    }
    if (cen == CEN_INVERSO)
    {
        for (int i = 0, j = n - 1; i < j; i++, j--)
        {
            Registro tmp = entrada[i];
            entrada[i] = entrada[j];
            entrada[j] = tmp;
        }
    }
    return 1;
}

/* Monta um acervo com a entrada, ordena, confere e destroi. */
static Metricas mede(const Registro *entrada, int n, const Metodo *met, Criterio c,
                     int *falhas)
{
    Metricas m = {0, 0, 0, 0, 0.0, ORDENA_ERRO_MEMORIA, 0};
    Acervo *a = bateria_monta_acervo(entrada, n);
    if (a == NULL)
    {
        (*falhas)++;
        return m;
    }
    m = met->f(a, c);
    if (m.erro != ORDENA_OK || acervo_tamanho(a) != n || !acervo_esta_ordenado(a, c))
    {
        printf("FALHA: %s com n = %d nao ordenou o acervo.\n", met->nome, n);
        (*falhas)++;
    }
    acervo_destroi(a);
    return m;
}

static void imprime_fator(long long atual, long long anterior)
{
    if (anterior > 0)
    {
        printf(" %.2fx |", (double)atual / (double)anterior);
    }
    else
    {
        printf(" - |");
    }
}

int bateria_carrega_base(const char *arquivo, Registro *base, int n)
{
    Acervo *original = acervo_carrega(arquivo);
    if (original == NULL)
    {
        printf("Nao foi possivel ler %s.\n", arquivo);
        return 1;
    }
    int total = acervo_tamanho(original);
    if (total < n)
    {
        printf("O arquivo tem %d registros; sao necessarios %d.\n", total, n);
        acervo_destroi(original);
        return 1;
    }
    acervo_exporta(original, base, n);
    acervo_destroi(original);
    embaralha(base, n, BATERIA_SEMENTE);
    return 0;
}

int bateria_executa(const char *arquivo, Criterio c)
{
    int maior = TAMANHOS[QTD_TAMANHOS - 1];
    Registro *base = malloc((size_t)maior * sizeof(Registro));
    Registro *entrada = malloc((size_t)maior * sizeof(Registro));
    if (base == NULL || entrada == NULL)
    {
        printf("Sem memoria para a bateria.\n");
        free(base);
        free(entrada);
        return 1;
    }
    if (bateria_carrega_base(arquivo, base, maior) != 0)
    {
        free(base);
        free(entrada);
        return 1;
    }

    int falhas = 0;
    Metricas res[QTD_TAMANHOS][QTD_PRINCIPAIS];
    Metricas lista[QTD_TAMANHOS];

    printf("\n# Bateria do E5\n\n");
    printf("Criterio: %s | sizeof(Registro) = %zu bytes | ", criterio_nome(c), sizeof(Registro));
    printf("base embaralhada com semente %u, recorte = n primeiros\n", BATERIA_SEMENTE);
    printf("(medindo, os metodos quadraticos levam alguns segundos...)\n");
    fflush(stdout);

    for (int t = 0; t < QTD_TAMANHOS; t++)
    {
        int n = TAMANHOS[t];
        prepara_entrada(base, n, CEN_ALEATORIO, c, entrada);
        for (int k = 0; k < QTD_PRINCIPAIS; k++)
        {
            res[t][k] = mede(entrada, n, &PRINCIPAIS[k], c, &falhas);
        }
        lista[t] = mede(entrada, n, &TODOS[4], c, &falhas);
    }

    /* Tabela 1: as doze medicoes. */
    printf("\n## 1. Curva de crescimento (entrada aleatoria)\n\n");
    printf("| n | metodo | C(n) | C(n)/C(n/2) | M(n) | M(n)/M(n/2) | tempo (ms) |\n");
    printf("|---:|---|---:|---:|---:|---:|---:|\n");
    for (int k = 0; k < QTD_PRINCIPAIS; k++)
    {
        for (int t = 0; t < QTD_TAMANHOS; t++)
        {
            Metricas *m = &res[t][k];
            printf("| %d | %s | %lld |", TAMANHOS[t], PRINCIPAIS[k].nome, m->comparacoes);
            imprime_fator(m->comparacoes, t > 0 ? res[t - 1][k].comparacoes : 0);
            printf(" %lld |", m->movimentacoes);
            imprime_fator(m->movimentacoes, t > 0 ? res[t - 1][k].movimentacoes : 0);
            printf(" %.3f |\n", m->tempo_ms);
        }
    }

    /* Tabela 2: memoria. */
    printf("\n## 2. Memoria\n\n");
    printf("| n | vetor auxiliar do merge (bytes) | bytes movidos: insercao | selecao | merge |\n");
    printf("|---:|---:|---:|---:|---:|\n");
    for (int t = 0; t < QTD_TAMANHOS; t++)
    {
        printf("| %d | %zu | %lld | %lld | %lld |\n", TAMANHOS[t], res[t][2].memoria_aux,
               res[t][0].movimentacoes * (long long)sizeof(Registro),
               res[t][1].movimentacoes * (long long)sizeof(Registro),
               res[t][2].movimentacoes * (long long)sizeof(Registro));
    }
    printf("\nInsercao e selecao: 0 bytes de memoria adicional.\n");

    /* Tabela 3: cenarios de entrada com n = 5000. */
    printf("\n## 3. Cenarios de entrada (n = %d)\n\n", maior);
    printf("| metodo | entrada | C(n) | M(n) | tempo (ms) |\n");
    printf("|---|---|---:|---:|---:|\n");
    for (int k = 0; k < QTD_TODOS; k++)
    {
        for (int s = CEN_ALEATORIO; s <= CEN_INVERSO; s++)
        {
            if (!prepara_entrada(base, maior, (Cenario)s, c, entrada))
            {
                falhas++;
                continue;
            }
            Metricas m = mede(entrada, maior, &TODOS[k], c, &falhas);
            printf("| %s | %s | %lld | %lld | %.3f |\n", TODOS[k].nome, NOME_CENARIO[s],
                   m.comparacoes, m.movimentacoes, m.tempo_ms);
            fflush(stdout);
        }
    }

    /* Tabela 4: desafio, merge com vetor x merge na lista. */
    printf("\n## 4. Desafio: merge com vetor auxiliar x merge religando a lista\n\n");
    printf("| n | C(n) vetor | C(n) lista | M(n) vetor | M(n) lista | ponteiros religados (lista) | memoria aux vetor | memoria aux lista | tempo vetor (ms) | tempo lista (ms) |\n");
    printf("|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n");
    for (int t = 0; t < QTD_TAMANHOS; t++)
    {
        printf("| %d | %lld | %lld | %lld | %lld | %lld | %zu | %zu | %.3f | %.3f |\n", TAMANHOS[t],
               res[t][2].comparacoes, lista[t].comparacoes, res[t][2].movimentacoes,
               lista[t].movimentacoes, lista[t].religacoes, res[t][2].memoria_aux,
               lista[t].memoria_aux, res[t][2].tempo_ms, lista[t].tempo_ms);
    }

    free(base);
    free(entrada);

    if (falhas == 0)
    {
        printf("\nTodas as ordenacoes foram conferidas: o acervo ficou em ordem em todas.\n");
    }
    else
    {
        printf("\n%d medicoes falharam.\n", falhas);
    }
    return falhas != 0;
}
