/* main.c -- E7 - Busca no acervo.
 *
 * Compara a busca sequencial com a binaria e calcula o ponto de equilibrio.
 * O menu do E6 continua funcionando com ./acervo --menu (esta em menu.c).
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "acervo.h"
#include "ordenacao.h"
#include "busca.h"
#include "menu.h"

typedef struct
{
    char texto[81]; /* o nome tem ate 79 letras, e nos ausentes ainda entra o '#' */
} Nome;

/* Resultado de um lote de n buscas. */
typedef struct
{
    double media; /* media de acessos por busca */
    int achados;
    double tempo_ms;
} Lote;

typedef ResultadoBusca (*FuncBusca)(const Acervo *, const char *);

static void erro(const char *msg)
{
    printf("Erro: %s.\n", msg);
    exit(1);
}

/* Busca os n nomes e guarda em pos a posicao que cada busca devolveu. */
static Lote roda_lote(FuncBusca busca, const Acervo *a, const Nome *nomes, int n, int *pos)
{
    Lote l;
    long long total = 0;
    l.achados = 0;

    clock_t inicio = clock();
    for (int i = 0; i < n; i++)
    {
        ResultadoBusca r = busca(a, nomes[i].texto);
        total += r.acessos;
        pos[i] = r.posicao;
        if (r.posicao != -1)
        {
            l.achados++;
        }
    }
    clock_t fim = clock();

    l.tempo_ms = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    l.media = (double)total / n;
    return l;
}

static void imprime_linha(const char *busca, Lote pres, Lote aus)
{
    printf("| %-32s | %10.2f | %10.2f | %10.3f | %10.3f | %10.3f |\n", busca, pres.media,
           aus.media, pres.tempo_ms, aus.tempo_ms, pres.tempo_ms + aus.tempo_ms);
}

/* Pergunta 3: ve em quantas buscas a sequencial e a binaria devolveram
 * registros diferentes e mostra o primeiro caso. */
static void compara_repetidos(const Acervo *a, const Registro *original, const int *pos_seq,
                              const int *pos_bin, int n)
{
    int diferentes = 0;
    for (int i = 0; i < n; i++)
    {
        /* pos_seq vale na ordem do arquivo e pos_bin no acervo ordenado */
        int id_seq = original[pos_seq[i]].id;
        int id_bin = acervo_obter(a, pos_bin[i])->id;
        if (id_seq != id_bin)
        {
            if (diferentes == 0)
            {
                printf("Exemplo: \"%s\" | sequencial: id %d | binaria: id %d\n",
                       original[i].nome, id_seq, id_bin);
            }
            diferentes++;
        }
    }
    printf("Registros diferentes em %d das %d buscas com nomes presentes\n", diferentes, n);
}

int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        return menu_executa(argc, argv);
    }

    Acervo *a = acervo_carrega(ARQUIVO_ACERVO);
    int n = acervo_tamanho(a);
    if (n <= 0)
    {
        erro("nao deu para carregar o acervo.txt");
    }

    Registro *original = malloc(n * sizeof(Registro)); /* copia na ordem do arquivo */
    Nome *presentes = malloc(n * sizeof(Nome));
    Nome *ausentes = malloc(n * sizeof(Nome));
    int *pos_seq = malloc(n * sizeof(int));
    int *pos_bin = malloc(n * sizeof(int));
    int *pos_aus = malloc(n * sizeof(int));
    if (original == NULL || presentes == NULL || ausentes == NULL || pos_seq == NULL ||
        pos_bin == NULL || pos_aus == NULL)
    {
        erro("faltou memoria");
    }

    /* Monta os nomes antes, para isso nao entrar no tempo das buscas. */
    acervo_exporta(a, original, n);
    for (int i = 0; i < n; i++)
    {
        strcpy(presentes[i].texto, original[i].nome);
        strcpy(ausentes[i].texto, original[i].nome);
        strcat(ausentes[i].texto, "#");
    }

    /* Busca sequencial, com o acervo na ordem do arquivo */
    Lote seq_pres = roda_lote(acervo_busca_sequencial, a, presentes, n, pos_seq);
    Lote seq_aus = roda_lote(acervo_busca_sequencial, a, ausentes, n, pos_aus);

    /* Ordena por nome com o mergesort do E5 */
    Metricas m = acervo_ordena_merge(a, CRIT_NOME);
    if (m.erro != ORDENA_OK || !acervo_esta_ordenado(a, CRIT_NOME))
    {
        erro("o acervo nao ficou ordenado por nome");
    }
    if (acervo_indexa(a) != ACERVO_OK)
    {
        erro("faltou memoria para o indice");
    }

    /* Busca binaria, com os mesmos nomes */
    Lote bin_pres = roda_lote(acervo_busca_binaria, a, presentes, n, pos_bin);
    Lote bin_aus = roda_lote(acervo_busca_binaria, a, ausentes, n, pos_aus);

    /* Tem que achar todos os presentes e nenhum ausente */
    if (seq_pres.achados != n || bin_pres.achados != n || seq_aus.achados != 0 ||
        bin_aus.achados != 0)
    {
        erro("alguma busca deu o resultado errado");
    }

    printf("=== E7 - Busca por nome no acervo | n = %d registros ===\n\n", n);
    printf("|                                  | Acessos medios          | Tempo (ms)                           |\n");
    printf("| Busca                            |  presentes |   ausentes |  presentes |   ausentes | dois lotes |\n");
    printf("|----------------------------------|-----------:|-----------:|-----------:|-----------:|-----------:|\n");
    imprime_linha("Sequencial (ordem do acervo.txt)", seq_pres, seq_aus);
    imprime_linha("Binaria (ordenado por nome)", bin_pres, bin_aus);

    printf("\nMergesort por nome: C(n) = %lld | M(n) = %lld | tempo = %.3f ms\n", m.comparacoes,
           m.movimentacoes, m.tempo_ms);

    /* k* = C(n) / (media da sequencial - media da binaria) */
    double economia = seq_pres.media - bin_pres.media;
    if (economia > 0)
    {
        double k = m.comparacoes / economia;
        printf("k* = %lld / (%.2f - %.2f) = %.2f\n", m.comparacoes, seq_pres.media,
               bin_pres.media, k);
        printf("ordenar compensa a partir de %.0f buscas\n", ceil(k));
    }
    else
    {
        printf("a binaria nao economizou acessos, entao ordenar nao compensa\n");
    }

    printf("\nTeoria: (n + 1)/2 = %.2f | n = %d | log2 n = %.2f\n", (n + 1) / 2.0, n, log2(n));

    Diagnostico d = acervo_diagnostica(a, CRIT_NOME);
    if (d.erro != ORDENA_OK)
    {
        erro("faltou memoria para contar os nomes repetidos");
    }
    printf("Registros com nome repetido: %d | nomes distintos: %d\n", d.empatados,
           d.chaves_distintas);
    compara_repetidos(a, original, pos_seq, pos_bin, n);

    free(original);
    free(presentes);
    free(ausentes);
    free(pos_seq);
    free(pos_bin);
    free(pos_aus);
    acervo_destroi(a);
    printf("nos vivos: %ld\n", acervo_nos_vivos());
    return 0;
}
