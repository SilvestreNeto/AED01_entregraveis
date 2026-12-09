/* busca.c -- E8 - Sistema integrado.
 *
 * Contamos 1 acesso para cada strcmp com o nome de um registro.
 */

#include <string.h>
#include "busca.h"
#include "acervo_interno.h"

ResultadoBusca acervo_busca_sequencial(const Acervo *a, const char *nome)
{
    ResultadoBusca res = {-1, 0};
    if (a == NULL || nome == NULL)
    {
        return res;
    }
    No *p = a->inicio;
    int i = 0;
    while (p != NULL)
    {
        res.acessos++;
        if (strcmp(p->reg.nome, nome) == 0)
        {
            res.posicao = i;
            return res;
        }
        p = p->prox;
        i++;
    }
    return res;
}

ResultadoBusca acervo_busca_binaria(const Acervo *a, const char *nome)
{
    ResultadoBusca res = {-1, 0};
    if (a == NULL || nome == NULL)
    {
        return res;
    }
    int esq = 0;
    int dir = a->tamanho - 1;
    while (esq <= dir)
    {
        int meio = (esq + dir) / 2;
        const Registro *r = acervo_obter(a, meio); /* rapido so depois do acervo_indexa */

        /* guarda o resultado para nao chamar strcmp duas vezes */
        int cmp = strcmp(nome, r->nome);
        res.acessos++;

        if (cmp == 0)
        {
            res.posicao = meio;
            return res;
        }
        else if (cmp < 0)
        {
            dir = meio - 1;
        }
        else
        {
            esq = meio + 1;
        }
    }
    return res;
}
