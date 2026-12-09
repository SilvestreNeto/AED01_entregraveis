/* experimento.c -- E8 - Sistema integrado.
 *
 * Opcao "Executar experimento" do menu. Trabalha sobre uma copia nova do
 * acervo.txt: o acervo do menu nao e tocado.
 *
 * Convencoes (as mesmas do E5 ao E7):
 *   C(n): +1 a cada comparacao entre chaves de dois registros.
 *   M(n): +1 a cada copia de um Registro inteiro (troca = 3).
 *   tempo: clock(), so durante a ordenacao. Cada ordenacao e repetida
 *          EXPERIMENTO_REPETICOES vezes sobre a mesma entrada e fica o
 *          menor tempo (o que menos sofreu interferencia do sistema).
 *          C(n) e M(n) sao iguais em todas as repeticoes, e isso e conferido.
 *   acessos: +1 a cada strcmp com o nome de um registro.
 *
 * Os n registros de cada medicao sao os n primeiros do arquivo, na ordem
 * do arquivo. O acervo.txt esta em ordem de id, que nao tem relacao com o
 * valor nem com o nome, entao para esses dois campos a entrada e aleatoria.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "experimento.h"
#include "busca.h"

#define QTD_TAMANHOS 5
static const int TAMANHOS[QTD_TAMANHOS] = {1000, 2000, 3000, 4000, 5000};

typedef Metricas (*FuncOrdena)(Acervo *, Criterio);

static Metricas ordena_quick(Acervo *a, Criterio c)
{
    return acervo_ordena_quick(a, c, EXPERIMENTO_PIVO);
}

typedef struct
{
    const char *nome; /* nome gravado no CSV */
    FuncOrdena f;
} Metodo;

static const Metodo METODOS[] = {
    {"selecao", acervo_ordena_selecao},
    {"bolha", acervo_ordena_bolha},
    {"insercao", acervo_ordena_insercao},
    {"mergesort", acervo_ordena_merge},
    {"quicksort", ordena_quick},
};
#define QTD_METODOS 5

/* Nome com espaco para o '#' dos ausentes (o nome tem ate 79 letras). */
typedef struct
{
    char texto[81];
} Nome;

typedef ResultadoBusca (*FuncBusca)(const Acervo *, const char *);

static Acervo *monta_acervo(const Registro *v, int n)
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

/* Media de acessos de um lote de n buscas; *achados conta as que acharam. */
static double media_acessos(FuncBusca busca, const Acervo *a, const Nome *nomes, int n,
                            int *achados)
{
    long long total = 0;
    *achados = 0;
    for (int i = 0; i < n; i++)
    {
        ResultadoBusca r = busca(a, nomes[i].texto);
        total += r.acessos;
        if (r.posicao != -1)
        {
            (*achados)++;
        }
    }
    return (double)total / n;
}

/* Ordena os n primeiros com cada metodo e grava uma linha por medicao. */
static int mede_ordenacao(const Registro *base, int n, FILE *csv)
{
    int falhas = 0;
    for (int k = 0; k < QTD_METODOS; k++)
    {
        Metricas m = {0};
        int ok = 1;
        for (int rep = 0; rep < EXPERIMENTO_REPETICOES && ok; rep++)
        {
            Acervo *a = monta_acervo(base, n);
            if (a == NULL)
            {
                printf("Sem memoria para montar o acervo de %d registros.\n", n);
                return 1;
            }
            Metricas r = METODOS[k].f(a, EXPERIMENTO_CRITERIO);
            ok = r.erro == ORDENA_OK && acervo_tamanho(a) == n &&
                 acervo_esta_ordenado(a, EXPERIMENTO_CRITERIO);
            acervo_destroi(a);
            if (rep == 0)
            {
                m = r;
            }
            else if (r.comparacoes != m.comparacoes || r.movimentacoes != m.movimentacoes)
            {
                ok = 0; /* a contagem tem de ser deterministica */
            }
            else if (r.tempo_ms < m.tempo_ms)
            {
                m.tempo_ms = r.tempo_ms;
            }
        }
        if (!ok)
        {
            printf("FALHA: %s com n = %d nao ordenou.\n", METODOS[k].nome, n);
            falhas++;
            continue;
        }
        fprintf(csv, "%s;%d;%lld;%lld;%.3f\n", METODOS[k].nome, n, m.comparacoes,
                m.movimentacoes, m.tempo_ms);
        printf("  %-10s n = %4d | C(n) = %9lld | M(n) = %9lld | %9.3f ms\n", METODOS[k].nome, n,
               m.comparacoes, m.movimentacoes, m.tempo_ms);
        fflush(stdout);
    }
    return falhas;
}

/* Buscas do E7 restritas aos n primeiros: os lotes sao os n nomes do
 * recorte (presentes) e os mesmos nomes com '#' no fim (ausentes). */
static int mede_busca(const Registro *base, int n, FILE *csv, FILE *csv_eq)
{
    Nome *presentes = malloc((size_t)n * sizeof(Nome));
    Nome *ausentes = malloc((size_t)n * sizeof(Nome));
    Acervo *a = monta_acervo(base, n);
    if (presentes == NULL || ausentes == NULL || a == NULL)
    {
        printf("Sem memoria para as buscas com n = %d.\n", n);
        free(presentes);
        free(ausentes);
        acervo_destroi(a);
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        strcpy(presentes[i].texto, base[i].nome);
        strcpy(ausentes[i].texto, base[i].nome);
        strcat(ausentes[i].texto, "#");
    }

    /* sequencial: acervo na ordem do arquivo */
    int achou_p, achou_a;
    double seq_p = media_acessos(acervo_busca_sequencial, a, presentes, n, &achou_p);
    double seq_a = media_acessos(acervo_busca_sequencial, a, ausentes, n, &achou_a);
    int falhas = (achou_p != n) + (achou_a != 0);

    /* binaria: ordena por nome com o mergesort e monta o indice */
    Metricas m = acervo_ordena_merge(a, CRIT_NOME);
    double bin_p = 0.0, bin_a = 0.0;
    if (m.erro != ORDENA_OK || !acervo_esta_ordenado(a, CRIT_NOME) || acervo_indexa(a) != ACERVO_OK)
    {
        falhas++;
    }
    else
    {
        bin_p = media_acessos(acervo_busca_binaria, a, presentes, n, &achou_p);
        bin_a = media_acessos(acervo_busca_binaria, a, ausentes, n, &achou_a);
        falhas += (achou_p != n) + (achou_a != 0);
    }

    if (falhas == 0)
    {
        fprintf(csv, "sequencial;%d;%.2f;%.2f\n", n, seq_p, seq_a);
        fprintf(csv, "binaria;%d;%.2f;%.2f\n", n, bin_p, bin_a);

        /* k* = custo de ordenar / economia por busca */
        double k = (double)m.comparacoes / (seq_p - bin_p);
        int compensa = (int)k + ((double)(int)k < k);
        fprintf(csv_eq, "%d;%lld;%.2f;%.2f;%.2f;%d\n", n, m.comparacoes, seq_p, bin_p, k, compensa);
        printf("  n = %4d | sequencial %8.2f / %8.2f | binaria %5.2f / %5.2f | "
               "mergesort por nome C(n) = %lld | k* = %.2f\n",
               n, seq_p, seq_a, bin_p, bin_a, m.comparacoes, k);
    }
    else
    {
        printf("FALHA: alguma busca com n = %d deu resultado errado.\n", n);
    }

    free(presentes);
    free(ausentes);
    acervo_destroi(a);
    return falhas;
}

int experimento_executa(const char *arquivo)
{
    Acervo *original = acervo_carrega(arquivo);
    if (original == NULL)
    {
        printf("Nao foi possivel ler %s.\n", arquivo);
        return 1;
    }
    int maior = TAMANHOS[QTD_TAMANHOS - 1];
    if (acervo_tamanho(original) < maior)
    {
        printf("O arquivo tem %d registros; o experimento precisa de %d.\n",
               acervo_tamanho(original), maior);
        acervo_destroi(original);
        return 1;
    }
    Registro *base = malloc((size_t)maior * sizeof(Registro));
    if (base == NULL)
    {
        printf("Sem memoria para o experimento.\n");
        acervo_destroi(original);
        return 1;
    }
    acervo_exporta(original, base, maior); /* ordem do arquivo */
    acervo_destroi(original);

    FILE *f_ord = fopen(EXPERIMENTO_CSV_ORDENACAO, "w");
    FILE *f_bus = fopen(EXPERIMENTO_CSV_BUSCA, "w");
    FILE *f_eq = fopen(EXPERIMENTO_CSV_EQUILIBRIO, "w");
    if (f_ord == NULL || f_bus == NULL || f_eq == NULL)
    {
        printf("Nao foi possivel criar os arquivos CSV.\n");
        if (f_ord)
            fclose(f_ord);
        if (f_bus)
            fclose(f_bus);
        if (f_eq)
            fclose(f_eq);
        free(base);
        return 1;
    }
    fprintf(f_ord, "metodo;n;comparacoes;movimentacoes;tempo_ms\n");
    fprintf(f_bus, "metodo;n;acessos_presentes;acessos_ausentes\n");
    fprintf(f_eq, "n;comparacoes_ordenar_nome;acessos_sequencial;acessos_binaria;k_estrela;compensa_a_partir_de\n");

    printf("\n=== E8 - Experimento | n primeiros registros de %s, na ordem do arquivo ===\n", arquivo);
    printf("Ordenacao por %s (quicksort com pivo: %s). Tempo = menor de %d execucoes.\n"
           "Os metodos quadraticos levam alguns segundos.\n\n",
           criterio_nome(EXPERIMENTO_CRITERIO), pivo_nome(EXPERIMENTO_PIVO), EXPERIMENTO_REPETICOES);
    int falhas = 0;
    for (int t = 0; t < QTD_TAMANHOS; t++)
    {
        falhas += mede_ordenacao(base, TAMANHOS[t], f_ord);
    }

    printf("\nBusca por nome: acessos medios (presentes / ausentes)\n");
    for (int t = 0; t < QTD_TAMANHOS; t++)
    {
        falhas += mede_busca(base, TAMANHOS[t], f_bus, f_eq);
    }

    int erro_gravacao = (fclose(f_ord) != 0) | (fclose(f_bus) != 0) | (fclose(f_eq) != 0);
    free(base);

    if (erro_gravacao)
    {
        printf("\nErro ao gravar os arquivos CSV.\n");
        return 1;
    }
    printf("\nGravados: %s, %s e %s.\n", EXPERIMENTO_CSV_ORDENACAO, EXPERIMENTO_CSV_BUSCA,
           EXPERIMENTO_CSV_EQUILIBRIO);
    if (falhas == 0)
    {
        printf("Todas as ordenacoes e buscas foram conferidas.\n");
    }
    else
    {
        printf("%d verificacoes falharam.\n", falhas);
    }
    return falhas != 0;
}
