/* ordenacao.c -- E8 - Sistema integrado.
 *
 * Todos os metodos ordenam a propria lista encadeada do acervo.
 *
 * Convencao de contagem (a mesma em todos os metodos):
 *   C(n): +1 a cada chamada de ordena_compara entre dois registros do acervo.
 *   M(n): +1 a cada copia de um Registro inteiro (132 bytes).
 *         Uma troca custa 3 (tmp = x; x = y; y = tmp).
 *         Na insercao: retirar a chave = 1, cada deslocamento = 1,
 *         recolocar a chave = 1.
 *         No merge: cada copia para o vetor auxiliar = 1 e cada copia de
 *         volta para o acervo = 1.
 *         No quicksort (E6): copiar o pivo = 1 e cada troca = 3.
 *   Andar pela lista (p = p->prox) nao conta em nenhum dos dois.
 */

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenacao.h"
#include "acervo_interno.h"

int ordena_compara(const Registro *x, const Registro *y, Criterio c)
{
    switch (c)
    {
    case CRIT_ID:
        return (x->id > y->id) - (x->id < y->id);
    case CRIT_NOME:
        return strcmp(x->nome, y->nome);
    case CRIT_ANO:
        return (x->ano > y->ano) - (x->ano < y->ano);
    case CRIT_VALOR:
        return (x->valor > y->valor) - (x->valor < y->valor);
    }
    return 0;
}

const char *criterio_nome(Criterio c)
{
    switch (c)
    {
    case CRIT_ID:
        return "id";
    case CRIT_NOME:
        return "nome";
    case CRIT_ANO:
        return "ano";
    case CRIT_VALOR:
        return "valor";
    }
    return "?";
}

const char *pivo_nome(Pivo p)
{
    switch (p)
    {
    case PIVO_PRIMEIRO:
        return "primeiro elemento";
    case PIVO_MEDIANA3:
        return "mediana de tres";
    }
    return "?";
}

/* Comparacao instrumentada: e so aqui que C(n) e incrementado. */
static int compara(const Registro *x, const Registro *y, Criterio c, Metricas *m)
{
    m->comparacoes++;
    return ordena_compara(x, y, c);
}

static void troca(Registro *x, Registro *y, Metricas *m)
{
    Registro tmp = *x;
    *x = *y;
    *y = tmp;
    m->movimentacoes += 3;
}

static Metricas metricas_zeradas(void)
{
    Metricas m = {0, 0, 0, 0, 0.0, ORDENA_OK, 0};
    return m;
}

static double ms_desde(clock_t inicio)
{
    return (double)(clock() - inicio) * 1000.0 / CLOCKS_PER_SEC;
}

int acervo_esta_ordenado(const Acervo *a, Criterio c)
{
    if (a == NULL)
    {
        return 0;
    }
    for (No *p = a->inicio; p != NULL && p->prox != NULL; p = p->prox)
    {
        if (ordena_compara(&p->reg, &p->prox->reg, c) > 0)
        {
            return 0;
        }
    }
    return 1;
}

/* E6: diz o quanto o acervo ja esta em ordem pelo criterio c.
 * Para contar os empates, ordena uma copia com o merge (o acervo nao muda).
 * Usa ordena_compara direto, entao nao conta em C(n). */
Diagnostico acervo_diagnostica(const Acervo *a, Criterio c)
{
    Diagnostico d = {0, 0, 0, 0, 0, ORDENA_OK};
    if (a == NULL)
    {
        d.erro = ORDENA_ERRO_PONTEIRO;
        return d;
    }
    d.n = a->tamanho;
    if (d.n == 0)
    {
        return d;
    }

    d.runs = 1;
    for (No *p = a->inicio; p->prox != NULL; p = p->prox)
    {
        if (ordena_compara(&p->reg, &p->prox->reg, c) <= 0)
        {
            d.pares_em_ordem++;
        }
        else
        {
            d.runs++;
        }
    }

    /* empates: na copia ordenada as chaves iguais ficam juntas */
    Acervo *copia = acervo_cria();
    if (copia == NULL)
    {
        d.erro = ORDENA_ERRO_MEMORIA;
        return d;
    }
    for (No *p = a->inicio; p != NULL; p = p->prox)
    {
        if (acervo_insere(copia, p->reg) != ACERVO_OK)
        {
            acervo_destroi(copia);
            d.erro = ORDENA_ERRO_MEMORIA;
            return d;
        }
    }
    Metricas m = acervo_ordena_merge(copia, c);
    if (m.erro != ORDENA_OK)
    {
        acervo_destroi(copia);
        d.erro = m.erro;
        return d;
    }
    No *p = copia->inicio;
    while (p != NULL)
    {
        int grupo = 1;
        No *q = p->prox;
        while (q != NULL && ordena_compara(&p->reg, &q->reg, c) == 0)
        {
            grupo++;
            q = q->prox;
        }
        d.chaves_distintas++;
        if (grupo > 1)
        {
            d.empatados += grupo;
        }
        p = q;
    }
    acervo_destroi(copia);
    return d;
}

/* ---------------------------------------------------------------- selecao */

Metricas acervo_ordena_selecao(Acervo *a, Criterio c)
{
    Metricas m = metricas_zeradas();
    if (a == NULL)
    {
        m.erro = ORDENA_ERRO_PONTEIRO;
        return m;
    }
    clock_t t0 = clock();
    for (No *i = a->inicio; i != NULL && i->prox != NULL; i = i->prox)
    {
        No *menor = i;
        for (No *j = i->prox; j != NULL; j = j->prox)
        {
            if (compara(&j->reg, &menor->reg, c, &m) < 0)
            {
                menor = j;
            }
        }
        if (menor != i)
        {
            troca(&i->reg, &menor->reg, &m);
        }
    }
    m.tempo_ms = ms_desde(t0);
    return m;
}

/* ------------------------------------------------------------------ bolha */

Metricas acervo_ordena_bolha(Acervo *a, Criterio c)
{
    Metricas m = metricas_zeradas();
    if (a == NULL)
    {
        m.erro = ORDENA_ERRO_PONTEIRO;
        return m;
    }
    clock_t t0 = clock();
    No *limite = NULL; /* daqui para frente a lista ja esta no lugar */
    int trocou = 1;
    while (trocou && a->inicio != limite)
    {
        trocou = 0;
        No *p = a->inicio;
        while (p->prox != limite)
        {
            if (compara(&p->reg, &p->prox->reg, c, &m) > 0)
            {
                troca(&p->reg, &p->prox->reg, &m);
                trocou = 1;
            }
            p = p->prox;
        }
        limite = p;
    }
    m.tempo_ms = ms_desde(t0);
    return m;
}

/* --------------------------------------------------------------- insercao */

Metricas acervo_ordena_insercao(Acervo *a, Criterio c)
{
    Metricas m = metricas_zeradas();
    if (a == NULL)
    {
        m.erro = ORDENA_ERRO_PONTEIRO;
        return m;
    }
    clock_t t0 = clock();
    No *i = (a->inicio != NULL) ? a->inicio->prox : NULL;
    for (; i != NULL; i = i->prox)
    {
        Registro chave = i->reg;
        m.movimentacoes++;
        No *j = i->ant;
        while (j != NULL && compara(&j->reg, &chave, c, &m) > 0)
        {
            j->prox->reg = j->reg; /* desloca uma posicao para frente */
            m.movimentacoes++;
            j = j->ant;
        }
        No *destino = (j == NULL) ? a->inicio : j->prox;
        destino->reg = chave;
        m.movimentacoes++;
    }
    m.tempo_ms = ms_desde(t0);
    return m;
}

/* ------------------------------------------------- merge com vetor auxiliar
 *
 * Ordena os n nos que comecam em ini. A lista nao e religada: os registros
 * dos dois trechos ordenados sao copiados para aux e intercalados de volta
 * nos mesmos nos. aux tem o tamanho do acervo e e alocado uma unica vez.
 */
static void merge_rec(No *ini, int n, Registro *aux, Criterio c, Metricas *m)
{
    if (n < 2)
    {
        return; /* caso base: 0 ou 1 registro ja esta ordenado */
    }
    int n1 = n / 2;
    No *meio = ini;
    for (int k = 0; k < n1; k++)
    {
        meio = meio->prox;
    }
    merge_rec(ini, n1, aux, c, m);      /* metade esquerda: n1 < n */
    merge_rec(meio, n - n1, aux, c, m); /* metade direita: n - n1 < n */

    No *p = ini;
    for (int k = 0; k < n; k++)
    {
        aux[k] = p->reg;
        m->movimentacoes++;
        p = p->prox;
    }

    int i = 0;  /* esquerda: aux[0 .. n1) */
    int j = n1; /* direita:  aux[n1 .. n) */
    p = ini;
    while (i < n1 && j < n)
    {
        /* so pega da direita se for estritamente menor: merge estavel */
        if (compara(&aux[j], &aux[i], c, m) < 0)
        {
            p->reg = aux[j++];
        }
        else
        {
            p->reg = aux[i++];
        }
        m->movimentacoes++;
        p = p->prox;
    }
    while (i < n1)
    {
        p->reg = aux[i++];
        m->movimentacoes++;
        p = p->prox;
    }
    while (j < n)
    {
        p->reg = aux[j++];
        m->movimentacoes++;
        p = p->prox;
    }
}

Metricas acervo_ordena_merge(Acervo *a, Criterio c)
{
    Metricas m = metricas_zeradas();
    if (a == NULL)
    {
        m.erro = ORDENA_ERRO_PONTEIRO;
        return m;
    }
    if (a->tamanho < 2)
    {
        return m;
    }
    clock_t t0 = clock();
    size_t bytes = (size_t)a->tamanho * sizeof(Registro);
    Registro *aux = malloc(bytes); /* unica alocacao do metodo */
    if (aux == NULL)
    {
        m.erro = ORDENA_ERRO_MEMORIA;
        return m;
    }
    m.memoria_aux = bytes;
    merge_rec(a->inicio, a->tamanho, aux, c, &m);
    free(aux);
    m.tempo_ms = ms_desde(t0);
    return m;
}

/* --------------------------------------- desafio: merge religando ponteiros
 *
 * Nenhum registro e copiado (M(n) = 0) e nao ha vetor auxiliar. O custo
 * extra e andar ate o meio de cada trecho para corta-lo em dois.
 */
static No *intercala_lista(No *x, No *y, Criterio c, Metricas *m)
{
    No *cabeca = NULL;
    No **cauda = &cabeca;
    while (x != NULL && y != NULL)
    {
        if (compara(&y->reg, &x->reg, c, m) < 0)
        {
            *cauda = y;
            y = y->prox;
        }
        else
        {
            *cauda = x;
            x = x->prox;
        }
        m->religacoes++;
        cauda = &(*cauda)->prox;
    }
    *cauda = (x != NULL) ? x : y;
    m->religacoes++;
    return cabeca;
}

/* Ordena a lista de n nos que comeca em ini e termina em NULL. */
static No *merge_lista_rec(No *ini, int n, Criterio c, Metricas *m)
{
    if (n < 2)
    {
        return ini;
    }
    int n1 = n / 2;
    No *ultimo_esq = ini;
    for (int k = 1; k < n1; k++)
    {
        ultimo_esq = ultimo_esq->prox;
    }
    No *dir = ultimo_esq->prox;
    ultimo_esq->prox = NULL; /* corta a lista em duas */
    m->religacoes++;

    No *esq = merge_lista_rec(ini, n1, c, m);
    dir = merge_lista_rec(dir, n - n1, c, m);
    return intercala_lista(esq, dir, c, m);
}

Metricas acervo_ordena_merge_lista(Acervo *a, Criterio c)
{
    Metricas m = metricas_zeradas();
    if (a == NULL)
    {
        m.erro = ORDENA_ERRO_PONTEIRO;
        return m;
    }
    if (a->tamanho < 2)
    {
        return m;
    }
    acervo_descarta_indice(a); /* E7: os nos vao trocar de posicao */
    clock_t t0 = clock();
    a->inicio = merge_lista_rec(a->inicio, a->tamanho, c, &m);

    /* a intercalacao so acerta prox: refaz ant e fim numa passada */
    No *anterior = NULL;
    for (No *p = a->inicio; p != NULL; p = p->prox)
    {
        p->ant = anterior;
        anterior = p;
    }
    a->fim = anterior;
    m.tempo_ms = ms_desde(t0);
    return m;
}

/* E6: quicksort com a particao do Ziviani (Aula 13).
 *
 * Como a lista nao tem indice, i e j sao "cursores": guardam o no e a
 * posicao dele. i anda pelo prox e j pelo ant. As posicoes servem para os
 * testes i <= j, esq < j e i < dir. Assim como no E5, as trocas mudam so os
 * registros dentro dos nos, os ponteiros da lista ficam iguais.
 *
 * Contagem: C(n) conta toda chamada de compara (inclusive as da mediana).
 * M(n): copiar o pivo = 1, cada troca = 3 (mesmo quando i == j).
 */

typedef struct
{
    No *no;
    int pos; /* 0 = primeiro no da lista */
} Cursor;

static void avanca(Cursor *k)
{
    k->no = k->no->prox;
    k->pos++;
}

static void recua(Cursor *k)
{
    k->no = k->no->ant;
    k->pos--;
}

/* Pivo B: mediana entre o primeiro, o do meio e o ultimo do trecho.
 * So escolhe, nao move nada. Com menos de 3 registros devolve o primeiro. */
static Cursor mediana_de_tres(Cursor esq, Cursor dir, Criterio c, Metricas *m)
{
    Cursor meio = esq;
    for (int k = 0; k < (dir.pos - esq.pos) / 2; k++)
    {
        avanca(&meio);
    }
    if (dir.pos - esq.pos + 1 < 3)
    {
        return meio;
    }
    const Registro *a = &esq.no->reg;
    const Registro *b = &meio.no->reg;
    const Registro *z = &dir.no->reg;
    if (compara(a, b, c, m) < 0)
    {
        if (compara(b, z, c, m) <= 0)
            return meio; /* a < b <= z */
        if (compara(a, z, c, m) < 0)
            return dir; /* a < z < b */
        return esq;
    }
    if (compara(a, z, c, m) <= 0)
        return esq; /* b <= a <= z */
    if (compara(b, z, c, m) < 0)
        return dir; /* b < z < a */
    return meio;
}

static void particao(Cursor esq, Cursor dir, Criterio c, Pivo p, Metricas *m,
                     Cursor *i, Cursor *j)
{
    Cursor k = esq; /* pivo A: primeiro elemento */
    if (p == PIVO_MEDIANA3)
    {
        k = mediana_de_tres(esq, dir, c, m);
    }
    Registro x = k.no->reg;
    m->movimentacoes++;
    *i = esq;
    *j = dir;
    do
    {
        while (compara(&i->no->reg, &x, c, m) < 0)
            avanca(i);
        while (compara(&x, &j->no->reg, c, m) < 0)
            recua(j);
        if (i->pos <= j->pos)
        {
            troca(&i->no->reg, &j->no->reg, m);
            avanca(i);
            recua(j);
        }
    } while (i->pos <= j->pos);
    /* j pode terminar em -1 (no NULL), mas ai esq < j e falso e ele nao e usado */
}

static void quick_rec(Cursor esq, Cursor dir, Criterio c, Pivo p, Metricas *m, int nivel)
{
    if (nivel > m->profundidade_max)
    {
        m->profundidade_max = nivel;
    }
    Cursor i, j;
    particao(esq, dir, c, p, m, &i, &j);
    if (esq.pos < j.pos)
    {
        quick_rec(esq, j, c, p, m, nivel + 1);
    }
    if (i.pos < dir.pos)
    {
        quick_rec(i, dir, c, p, m, nivel + 1);
    }
}

Metricas acervo_ordena_quick(Acervo *a, Criterio c, Pivo p)
{
    Metricas m = metricas_zeradas();
    if (a == NULL)
    {
        m.erro = ORDENA_ERRO_PONTEIRO;
        return m;
    }
    if (a->tamanho < 2)
    {
        return m;
    }
    clock_t t0 = clock();
    Cursor esq = {a->inicio, 0};
    Cursor dir = {a->fim, a->tamanho - 1};
    quick_rec(esq, dir, c, p, &m, 1);
    m.tempo_ms = ms_desde(t0);
    return m;
}
