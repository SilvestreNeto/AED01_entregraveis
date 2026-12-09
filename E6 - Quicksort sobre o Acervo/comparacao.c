/* comparacao.c -- E6 - Quicksort sobre o acervo.
 *
 * Opcao 11 (comparacao_executa): tabela mergesort x quicksort.
 * Opcao 12 (comparacao_valida): testes do quicksort.
 *
 * As duas partem da mesma ordem da medicao de n = 5000 do E5: o acervo.txt
 * e lido de novo e embaralhado com bateria_carrega_base (semente 2026).
 * Nao usamos o acervo do menu porque ele pode ter sido ordenado antes.
 *
 * Cada metodo ordena uma copia nova. As conferencias (copia igual a entrada,
 * saida ordenada, mesmos registros, empates invertidos) ficam fora do
 * cronometro e usam ordena_compara direto, entao nao contam em C(n).
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "comparacao.h"
#include "bateria.h"

typedef struct
{
    const char *nome;
    int quick; /* 0 = mergesort, 1 = quicksort */
    Pivo pivo;
} Metodo;

#define QTD_METODOS 3

static const Metodo METODOS[QTD_METODOS] = {
    {"Mergesort (E5)", 0, PIVO_PRIMEIRO},
    {"Quicksort - pivo primeiro elemento", 1, PIVO_PRIMEIRO},
    {"Quicksort - pivo mediana de tres", 1, PIVO_MEDIANA3},
};

static Metricas executa(const Metodo *met, Acervo *a, Criterio c)
{
    if (met->quick)
    {
        return acervo_ordena_quick(a, c, met->pivo);
    }
    return acervo_ordena_merge(a, c);
}

static int mesmo_registro(const Registro *x, const Registro *y)
{
    return x->id == y->id && strcmp(x->nome, y->nome) == 0 && x->ano == y->ano &&
           x->valor == y->valor && strcmp(x->categoria, y->categoria) == 0;
}

/* pos[id] = posicao do registro na entrada (-1 se o id nao existe).
 * Os ids do acervo sao unicos e positivos, entao da para indexar por eles. */
static int *monta_posicoes(const Registro *v, int n, int *tam)
{
    int maior = 0;
    for (int k = 0; k < n; k++)
    {
        if (v[k].id < 0)
        {
            return NULL;
        }
        if (v[k].id > maior)
        {
            maior = v[k].id;
        }
    }
    int *pos = malloc((size_t)(maior + 1) * sizeof(int));
    if (pos == NULL)
    {
        return NULL;
    }
    for (int k = 0; k <= maior; k++)
    {
        pos[k] = -1;
    }
    for (int k = 0; k < n; k++)
    {
        pos[v[k].id] = k;
    }
    *tam = maior + 1;
    return pos;
}

typedef struct
{
    const Registro *v; /* a entrada */
    int n;
    int *pos; /* posicao de cada id na entrada */
    int tam_pos;
} Entrada;

static void entrada_prepara(Entrada *e, const Registro *v, int n)
{
    e->v = v;
    e->n = n;
    e->tam_pos = 0;
    e->pos = monta_posicoes(v, n, &e->tam_pos);
}

static int posicao(const Entrada *e, int id)
{
    if (e->pos == NULL || id < 0 || id >= e->tam_pos)
    {
        return -1;
    }
    return e->pos[id];
}

/* A saida tem exatamente os registros da entrada? Cada id tem que aparecer
 * uma vez so e com os mesmos dados. */
static int eh_permutacao(const Registro *saida, const Entrada *e)
{
    if (e->pos == NULL)
    {
        return 0;
    }
    char *visto = calloc((size_t)e->n, 1);
    if (visto == NULL)
    {
        return 0;
    }
    int ok = 1;
    for (int k = 0; k < e->n && ok; k++)
    {
        int p = posicao(e, saida[k].id);
        if (p < 0 || visto[p] || !mesmo_registro(&saida[k], &e->v[p]))
        {
            ok = 0;
        }
        else
        {
            visto[p] = 1;
        }
    }
    free(visto);
    return ok;
}

typedef struct
{
    Metricas m;
    int copia_identica; /* a copia comecou igual a entrada */
    int ordenado;
    int permutacao;
    int pares_empatados; /* vizinhos com a mesma chave na saida */
    int invertidos;      /* desses, quantos ficaram fora da ordem original */
} Resultado;

static int resultado_ok(const Resultado *r)
{
    return r->copia_identica && r->ordenado && r->permutacao;
}

/* Ordena uma copia nova da entrada com o metodo e confere o resultado.
 * buf (n registros) e so para as conferencias. Devolve 0 se faltou memoria. */
static int mede(const Metodo *met, Criterio c, const Entrada *e, Registro *buf, Resultado *r)
{
    Metricas vazia = {0, 0, 0, 0, 0.0, ORDENA_ERRO_MEMORIA, 0};
    r->m = vazia;
    r->copia_identica = 0;
    r->ordenado = 0;
    r->permutacao = 0;
    r->pares_empatados = 0;
    r->invertidos = -1;

    Acervo *copia = bateria_monta_acervo(e->v, e->n);
    if (copia == NULL)
    {
        printf("Sem memoria para a copia de trabalho.\n");
        return 0;
    }

    /* antes: a copia esta igual a entrada? */
    int lidos = acervo_exporta(copia, buf, e->n);
    r->copia_identica = (lidos == e->n);
    for (int k = 0; k < lidos && r->copia_identica; k++)
    {
        r->copia_identica = mesmo_registro(&buf[k], &e->v[k]);
    }

    r->m = executa(met, copia, c);

    /* depois: ordenado, mesmos registros e empates invertidos */
    lidos = acervo_exporta(copia, buf, e->n);
    r->ordenado = (r->m.erro == ORDENA_OK && acervo_esta_ordenado(copia, c));
    r->permutacao = (lidos == e->n && acervo_tamanho(copia) == e->n && eh_permutacao(buf, e));

    if (e->pos != NULL)
    {
        r->invertidos = 0;
        for (int k = 0; k + 1 < lidos; k++)
        {
            if (ordena_compara(&buf[k], &buf[k + 1], c) == 0)
            {
                r->pares_empatados++;
                if (posicao(e, buf[k].id) > posicao(e, buf[k + 1].id))
                {
                    r->invertidos++;
                }
            }
        }
    }

    acervo_destroi(copia);
    return 1;
}

static Diagnostico diagnostica(const Registro *v, int n, Criterio c)
{
    Diagnostico d = {0, 0, 0, 0, 0, ORDENA_ERRO_MEMORIA};
    Acervo *a = bateria_monta_acervo(v, n);
    if (a != NULL)
    {
        d = acervo_diagnostica(a, c);
        acervo_destroi(a);
    }
    return d;
}

static double porcentagem(int parte, int todo)
{
    return (todo > 0) ? 100.0 * parte / todo : 0.0;
}

static void imprime_falhas(const Resultado *r, const char *rotulo)
{
    printf("FALHA - %s:%s%s%s\n", rotulo,
           r->copia_identica ? "" : " a copia nao tinha a ordem de entrada;",
           r->ordenado ? "" : " a saida nao esta em ordem;",
           r->permutacao ? "" : " a saida nao e uma permutacao da entrada;");
}

/* ------------------------------------------------------------- opcao 11 */

static void imprime_tabela(Criterio c, int n, const Resultado *res)
{
    printf("\n=== E6 - Mergesort x Quicksort | acervo completo (n = %d) | criterio: %s ===\n\n", n,
           criterio_nome(c));
    printf("| %-34s | %9s | %9s | %10s |\n", "Metodo", "C(n)", "M(n)", "Tempo (ms)");
    printf("|------------------------------------|----------:|----------:|-----------:|\n");
    for (int k = 0; k < QTD_METODOS; k++)
    {
        printf("| %-34s | %9lld | %9lld | %10.3f |\n", METODOS[k].nome, res[k].m.comparacoes,
               res[k].m.movimentacoes, res[k].m.tempo_ms);
    }
}

static void imprime_complemento(Criterio c, int n, const Diagnostico *d, const Resultado *res,
                                int falhas)
{
    const Resultado *ms = &res[0];
    const Resultado *qa = &res[1];
    const Resultado *qb = &res[2];
    int pares = (n > 0) ? n - 1 : 0;

    printf("\nEntrada: acervo.txt embaralhado como na medicao de n = %d do E5 (semente %u)\n", n,
           BATERIA_SEMENTE);
    printf("Ordem inicial: pares em ordem: %d/%d (%.2f%%) | runs: %d | empatados: %d\n",
           d->pares_em_ordem, pares, porcentagem(d->pares_em_ordem, pares), d->runs,
           d->empatados);

    double nlog = n * log2((double)n);
    printf("Referencias: n*log2 n = %.1f | 1.386*n*log2 n = %.1f | MS %.3f (C/n*log2 n) | "
           "QS-A %.3f | QS-B %.3f (C/1.386*n*log2 n)\n",
           nlog, 1.386 * nlog, ms->m.comparacoes / nlog, qa->m.comparacoes / (1.386 * nlog),
           qb->m.comparacoes / (1.386 * nlog));
    printf("Profundidade maxima da recursao: QS-A %d | QS-B %d\n", qa->m.profundidade_max,
           qb->m.profundidade_max);
    printf("Memoria auxiliar: mergesort %zu B (n x %zu B) | quicksort %zu B (so a pilha)\n",
           ms->m.memoria_aux, sizeof(Registro), qa->m.memoria_aux + qb->m.memoria_aux);

    if (d->empatados == 0)
    {
        printf("Estabilidade: o criterio %s nao tem empates\n", criterio_nome(c));
    }
    else if (ms->invertidos < 0)
    {
        printf("Estabilidade: nao avaliada\n");
    }
    else
    {
        printf("Estabilidade: %d pares vizinhos empatados na saida | invertidos: MS %d | "
               "QS-A %d | QS-B %d\n",
               ms->pares_empatados, ms->invertidos, qa->invertidos, qb->invertidos);
    }

    if (falhas == 0)
    {
        printf("Verificacao: as 3 saidas estao ordenadas e com os mesmos registros - OK\n");
    }
    else
    {
        printf("Verificacao: %d das 3 execucoes falharam\n", falhas);
        for (int k = 0; k < QTD_METODOS; k++)
        {
            if (!resultado_ok(&res[k]))
            {
                imprime_falhas(&res[k], METODOS[k].nome);
            }
        }
    }
}

int comparacao_executa(const char *arquivo, Criterio c)
{
    const int n = COMPARACAO_N;
    Registro *base = malloc((size_t)n * sizeof(Registro));
    Registro *buf = malloc((size_t)n * sizeof(Registro));
    if (base == NULL || buf == NULL)
    {
        printf("Sem memoria para a comparacao.\n");
        free(base);
        free(buf);
        return 1;
    }
    if (bateria_carrega_base(arquivo, base, n) != 0)
    {
        free(base);
        free(buf);
        return 1;
    }
    Entrada e;
    entrada_prepara(&e, base, n);

    Resultado res[QTD_METODOS];
    int falhas = 0;
    for (int k = 0; k < QTD_METODOS; k++)
    {
        if (!mede(&METODOS[k], c, &e, buf, &res[k]) || !resultado_ok(&res[k]))
        {
            falhas++;
        }
    }

    Diagnostico d = diagnostica(base, n, c);
    imprime_tabela(c, n, res);
    imprime_complemento(c, n, &d, res, falhas);

    free(e.pos);
    free(base);
    free(buf);
    return falhas != 0;
}

/* ------------------------------------------------------------- opcao 12 */

static void imprime_linha_falha(const Resultado *r, const Metodo *met)
{
    if (!resultado_ok(r))
    {
        imprime_falhas(r, met->nome);
    }
    fflush(stdout);
}

int comparacao_valida(const char *arquivo)
{
    const int n = COMPARACAO_N;
    Registro *base = malloc((size_t)n * sizeof(Registro));
    Registro *ordenada = malloc((size_t)n * sizeof(Registro));
    Registro *buf = malloc((size_t)n * sizeof(Registro));
    if (base == NULL || ordenada == NULL || buf == NULL)
    {
        printf("Sem memoria para a validacao.\n");
        free(base);
        free(ordenada);
        free(buf);
        return 1;
    }
    if (bateria_carrega_base(arquivo, base, n) != 0)
    {
        free(base);
        free(ordenada);
        free(buf);
        return 1;
    }
    Entrada e;
    entrada_prepara(&e, base, n);
    int execucoes = 0;
    int falhas = 0;

    printf("\n=== E6 - Validacao do quicksort | n = %d ===\n", n);
    printf("Entrada: acervo.txt embaralhado como na medicao do E5 (semente %u).\n",
           BATERIA_SEMENTE);

    printf("\n## 1. Ordem inicial pelos 4 criterios\n\n");
    printf("| Criterio | Pares em ordem | %% em ordem | Runs | Empatados | Chaves distintas |\n");
    printf("|---|---:|---:|---:|---:|---:|\n");
    for (int c = 0; c < CRITERIO_QTD; c++)
    {
        Diagnostico d = diagnostica(base, n, (Criterio)c);
        int pares = (d.n > 0) ? d.n - 1 : 0;
        printf("| %s | %d/%d | %.2f%% | %d | %d | %d |\n", criterio_nome((Criterio)c),
               d.pares_em_ordem, pares, porcentagem(d.pares_em_ordem, pares), d.runs,
               d.empatados, d.chaves_distintas);
    }

    printf("\n## 2. Quatro criterios x tres metodos\n\n");
    printf("| Criterio | Metodo | Ordenado | Permutacao | C(n) | M(n) | Profundidade | "
           "Pares empatados invertidos |\n");
    printf("|---|---|:---:|:---:|---:|---:|---:|---:|\n");
    for (int c = 0; c < CRITERIO_QTD; c++)
    {
        for (int k = 0; k < QTD_METODOS; k++)
        {
            Resultado r;
            execucoes++;
            if (!mede(&METODOS[k], (Criterio)c, &e, buf, &r) || !resultado_ok(&r))
            {
                falhas++;
            }
            printf("| %s | %s | %s | %s | %lld | %lld | ", criterio_nome((Criterio)c),
                   METODOS[k].nome, r.ordenado ? "sim" : "NAO", r.permutacao ? "sim" : "NAO",
                   r.m.comparacoes, r.m.movimentacoes);
            if (METODOS[k].quick)
                printf("%d | ", r.m.profundidade_max);
            else
                printf("- | ");
            if (r.invertidos < 0)
                printf("- |\n");
            else
                printf("%d de %d |\n", r.invertidos, r.pares_empatados);
            imprime_linha_falha(&r, &METODOS[k]);
        }
    }

    /* pior caso do pivo A: a entrada ja vem ordenada pelo proprio criterio */
    printf("\n## 3. Pior caso: entrada ja ordenada pelo criterio\n\n");
    printf("Se o programa parar aqui sem mensagem, a pilha estourou.\n\n");
    printf("| Criterio | Metodo | Ordenado | Permutacao | C(n) | M(n) | Profundidade | "
           "Tempo (ms) | Recursao |\n");
    printf("|---|---|:---:|:---:|---:|---:|---:|---:|---|\n");
    fflush(stdout);
    for (int c = 0; c < CRITERIO_QTD; c++)
    {
        int pronta = 0;
        Acervo *a = bateria_monta_acervo(base, n);
        if (a != NULL)
        {
            Metricas mp = acervo_ordena_merge(a, (Criterio)c);
            pronta = (mp.erro == ORDENA_OK && acervo_exporta(a, ordenada, n) == n);
            acervo_destroi(a);
        }
        if (!pronta)
        {
            printf("FALHA ao preparar a entrada ordenada por %s.\n", criterio_nome((Criterio)c));
            falhas++;
            continue;
        }
        Entrada eo;
        entrada_prepara(&eo, ordenada, n);
        for (int k = 1; k < QTD_METODOS; k++) /* so os quicksorts */
        {
            Resultado r;
            execucoes++;
            if (!mede(&METODOS[k], (Criterio)c, &eo, buf, &r) || !resultado_ok(&r))
            {
                falhas++;
            }
            printf("| %s | %s | %s | %s | %lld | %lld | %d | %.3f | terminou normalmente |\n",
                   criterio_nome((Criterio)c), METODOS[k].nome, r.ordenado ? "sim" : "NAO",
                   r.permutacao ? "sim" : "NAO", r.m.comparacoes, r.m.movimentacoes,
                   r.m.profundidade_max, r.m.tempo_ms);
            imprime_linha_falha(&r, &METODOS[k]);
        }
        free(eo.pos);
    }

    if (falhas == 0)
        printf("\nValidacao: as %d ordenacoes estao em ordem e com os mesmos registros - OK\n",
               execucoes);
    else
        printf("\nValidacao: %d de %d verificacoes FALHARAM\n", falhas, execucoes);

    free(e.pos);
    free(base);
    free(ordenada);
    free(buf);
    return falhas != 0;
}
