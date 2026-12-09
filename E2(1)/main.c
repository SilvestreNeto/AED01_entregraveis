#include <stdio.h>
#include "acervo.h"

int main(void)
{
    printf("1) Carregando o acervo.txt...\n");
    Acervo *a = acervo_carrega("acervo.txt");
    if (a == NULL)
    {
        printf("Erro: nao foi possivel carregar o acervo.txt\n");
        printf("acervo_nos_vivos():\n");
        printf("%ld\n", acervo_nos_vivos());
        return 1;
    }
    printf("Registros carregados: %d\n\n", acervo_tamanho(a));

    printf("2) Os 10 primeiros registros:\n");
    acervo_imprime(a, 10);
    printf("\n");

    printf("3) Buscando um nome que existe (\"Mario Kart Wii\"):\n");
    int pos = acervo_busca_nome(a, "Mario Kart Wii");
    printf("Posicao encontrada: %d\n", pos);
    const Registro *r = acervo_obter(a, pos);
    if (r != NULL)
    {
        printf("Registro nessa posicao: id %d, %s\n", r->id, r->nome);
    }
    printf("\n");

    printf("4) Buscando um nome que nao existe (\"Jogo Que Nao Existe\"):\n");
    printf("Retorno: %d\n\n", acervo_busca_nome(a, "Jogo Que Nao Existe"));

    printf("5) Inserindo um registro novo (id 5001):\n");
    Registro novo = {5001, "Acervo E2: Lista Encadeada", 2026, 1.5f, "Puzzle"};
    printf("Tamanho antes: %d\n", acervo_tamanho(a));
    int ret = acervo_insere(a, novo);
    printf("Retorno de acervo_insere: %d\n", ret);
    printf("Tamanho depois: %d\n\n", acervo_tamanho(a));

    printf("6) Removendo o registro de id 1:\n");
    printf("Tamanho antes: %d\n", acervo_tamanho(a));
    ret = acervo_remove_id(a, 1);
    printf("Retorno de acervo_remove_id: %d\n", ret);
    printf("Tamanho depois: %d\n\n", acervo_tamanho(a));

    printf("7) Media do campo valor: %.6f\n\n", acervo_media_valor(a));

    printf("8) Destruindo o acervo...\n");
    acervo_destroi(a);
    printf("acervo_nos_vivos():\n");
    printf("%ld\n", acervo_nos_vivos());
    return 0;
}
