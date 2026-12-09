/* acervo_lista.c -- E8 - Sistema integrado. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "acervo.h"
#include "acervo_interno.h"

static long nos_vivos = 0;

Acervo *acervo_cria(void)
{
    Acervo *a = malloc(sizeof(Acervo));
    if (a == NULL)
    {
        return NULL;
    }
    a->inicio = NULL;
    a->fim = NULL;
    a->tamanho = 0;
    a->indice = NULL;
    return a;
}

void acervo_destroi(Acervo *a)
{
    if (a == NULL)
    {
        return;
    }
    No *atual = a->inicio;
    while (atual != NULL)
    {
        No *proximo = atual->prox;
        free(atual);
        nos_vivos--;
        atual = proximo;
    }
    free(a->indice);
    free(a);
}

long acervo_nos_vivos(void)
{
    return nos_vivos;
}

int acervo_tamanho(const Acervo *a)
{
    if (a == NULL)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    return a->tamanho;
}

int acervo_insere(Acervo *a, Registro r)
{
    if (a == NULL)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    No *novo = malloc(sizeof(No));
    if (novo == NULL)
    {
        return ACERVO_ERRO_MEMORIA;
    }
    acervo_descarta_indice(a);
    novo->reg = r;
    novo->prox = NULL;
    novo->ant = a->fim;
    if (a->fim == NULL)
    {
        a->inicio = novo;
    }
    else
    {
        a->fim->prox = novo;
    }
    a->fim = novo;
    a->tamanho++;
    nos_vivos++;
    return ACERVO_OK;
}

Acervo *acervo_carrega(const char *caminho)
{
    if (caminho == NULL)
    {
        return NULL;
    }
    FILE *f = fopen(caminho, "r");
    if (f == NULL)
    {
        return NULL;
    }
    Acervo *a = acervo_cria();
    if (a == NULL)
    {
        fclose(f);
        return NULL;
    }

    char linha[512];
    while (fgets(linha, sizeof linha, f) != NULL)
    {
        linha[strcspn(linha, "\r\n")] = '\0';

        char *campo_id = strtok(linha, ";");
        char *campo_nome = strtok(NULL, ";");
        char *campo_ano = strtok(NULL, ";");
        char *campo_valor = strtok(NULL, ";");
        char *campo_categoria = strtok(NULL, ";");
        if (campo_categoria == NULL)
        {
            continue;
        }

        Registro r = {0};
        if (sscanf(campo_id, "%d", &r.id) != 1)
        {
            continue;
        }
        if (sscanf(campo_ano, "%d", &r.ano) != 1)
        {
            continue;
        }
        if (sscanf(campo_valor, "%f", &r.valor) != 1)
        {
            continue;
        }
        strncpy(r.nome, campo_nome, sizeof(r.nome) - 1);
        strncpy(r.categoria, campo_categoria, sizeof(r.categoria) - 1);

        if (acervo_insere(a, r) != ACERVO_OK)
        {
            acervo_destroi(a);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    return a;
}

int acervo_busca_nome(const Acervo *a, const char *nome)
{
    if (a == NULL || nome == NULL)
    {
        return -1;
    }
    int pos = 0;
    No *p = a->inicio;
    while (p != NULL)
    {
        if (strcmp(p->reg.nome, nome) == 0)
        {
            return pos;
        }
        pos++;
        p = p->prox;
    }
    return -1;
}

const Registro *acervo_obter(const Acervo *a, int pos)
{
    if (a == NULL || pos < 0 || pos >= a->tamanho)
    {
        return NULL;
    }
    if (a->indice != NULL)
    {
        return &a->indice[pos]->reg;
    }
    No *p = a->inicio;
    for (int i = 0; i < pos; i++)
    {
        p = p->prox;
    }
    return &p->reg;
}

void acervo_imprime(const Acervo *a, int limite)
{
    if (a == NULL)
    {
        return;
    }
    int impressos = 0;
    No *p = a->inicio;
    while (p != NULL && (limite <= 0 || impressos < limite))
    {
        printf("%d | %s | %d | %.2f | %s\n",
               p->reg.id, p->reg.nome, p->reg.ano, p->reg.valor, p->reg.categoria);
        impressos++;
        p = p->prox;
    }
}

float acervo_media_valor(const Acervo *a)
{
    if (a == NULL || a->tamanho == 0)
    {
        return 0.0f;
    }
    double soma = 0.0;
    No *p = a->inicio;
    while (p != NULL)
    {
        soma += p->reg.valor;
        p = p->prox;
    }
    return (float)(soma / a->tamanho);
}

int acervo_remove_id(Acervo *a, int id)
{
    if (a == NULL)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    No *anterior = NULL;
    No *atual = a->inicio;
    while (atual != NULL && atual->reg.id != id)
    {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL)
    {
        return ACERVO_NAO_ENCONTRADO;
    }
    acervo_descarta_indice(a);

    if (anterior == NULL)
    {
        a->inicio = atual->prox;
    }
    else
    {
        anterior->prox = atual->prox;
    }
    if (atual->prox != NULL)
    {
        atual->prox->ant = anterior;
    }
    if (atual == a->fim)
    {
        a->fim = anterior;
    }

    free(atual);
    nos_vivos--;
    a->tamanho--;
    return ACERVO_OK;
}

static No *procura_no_id(const Acervo *a, int id)
{
    No *p = a->inicio;
    while (p != NULL && p->reg.id != id)
    {
        p = p->prox;
    }
    return p;
}

const Registro *acervo_obter_id(const Acervo *a, int id)
{
    if (a == NULL)
    {
        return NULL;
    }
    No *p = procura_no_id(a, id);
    if (p == NULL)
    {
        return NULL;
    }
    return &p->reg;
}

int acervo_altera(Acervo *a, Registro r)
{
    if (a == NULL)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    No *p = procura_no_id(a, r.id);
    if (p == NULL)
    {
        return ACERVO_NAO_ENCONTRADO;
    }
    p->reg = r;
    return ACERVO_OK;
}

int acervo_exporta(const Acervo *a, Registro *destino, int max)
{
    if (a == NULL || destino == NULL || max < 0)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    int copiados = 0;
    No *p = a->inicio;
    while (p != NULL && copiados < max)
    {
        destino[copiados] = p->reg;
        copiados++;
        p = p->prox;
    }
    return copiados;
}

/* E7: a busca binaria precisa ir direto no registro do meio e a lista nao
 * deixa, entao guardamos o endereco de cada no em um vetor. */
int acervo_indexa(Acervo *a)
{
    if (a == NULL)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    acervo_descarta_indice(a);
    if (a->tamanho == 0)
    {
        return ACERVO_OK;
    }
    a->indice = malloc((size_t)a->tamanho * sizeof(No *));
    if (a->indice == NULL)
    {
        return ACERVO_ERRO_MEMORIA;
    }
    No *p = a->inicio;
    for (int k = 0; k < a->tamanho; k++)
    {
        a->indice[k] = p;
        p = p->prox;
    }
    return ACERVO_OK;
}

void acervo_descarta_indice(Acervo *a)
{
    free(a->indice);
    a->indice = NULL;
}

static int iguais_sem_caixa(const char *x, const char *y)
{
    while (*x != '\0' && *y != '\0')
    {
        if (tolower((unsigned char)*x) != tolower((unsigned char)*y))
        {
            return 0;
        }
        x++;
        y++;
    }
    return *x == *y;
}

int acervo_filtra_categoria(const Acervo *a, const char *categoria)
{
    if (a == NULL || categoria == NULL)
    {
        return ACERVO_ERRO_PONTEIRO;
    }
    int achados = 0;
    for (No *p = a->inicio; p != NULL; p = p->prox)
    {
        if (iguais_sem_caixa(p->reg.categoria, categoria))
        {
            printf("%d | %s | %d | %.2f | %s\n", p->reg.id, p->reg.nome, p->reg.ano,
                   p->reg.valor, p->reg.categoria);
            achados++;
        }
    }
    return achados;
}

int acervo_maior_id(const Acervo *a)
{
    int maior = 0;
    if (a == NULL)
    {
        return 0;
    }
    for (No *p = a->inicio; p != NULL; p = p->prox)
    {
        if (p->reg.id > maior)
        {
            maior = p->reg.id;
        }
    }
    return maior;
}
