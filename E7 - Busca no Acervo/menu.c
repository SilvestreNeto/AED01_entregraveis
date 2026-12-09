/* menu.c -- E7 - Busca no acervo.
 *
 * E o main.c do E6. So trocamos o nome da main para menu_executa, porque o
 * main.c agora tem o experimento da busca.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "acervo.h"
#include "historico.h"
#include "triagem.h"
#include "ordenacao.h"
#include "bateria.h"
#include "comparacao.h"
#include "menu.h"

#define TAM_LINHA 256

static int le_texto(const char *prompt, char *dest, size_t tam)
{
    char linha[TAM_LINHA];
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(linha, sizeof linha, stdin) == NULL)
    {
        return 0;
    }
    if (strchr(linha, '\n') == NULL)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
    }
    linha[strcspn(linha, "\r\n")] = '\0';
    snprintf(dest, tam, "%s", linha);
    return 1;
}

static int le_int(const char *prompt, int minimo, int maximo, int *dest)
{
    char txt[TAM_LINHA];
    if (!le_texto(prompt, txt, sizeof txt))
    {
        return 0;
    }
    char *fim;
    long v = strtol(txt, &fim, 10);
    if (fim == txt || *fim != '\0' || v < minimo || v > maximo)
    {
        printf("Valor invalido.\n");
        return 0;
    }
    *dest = (int)v;
    return 1;
}

static int le_valor(const char *prompt, float *dest)
{
    char txt[TAM_LINHA];
    if (!le_texto(prompt, txt, sizeof txt))
    {
        return 0;
    }
    for (char *p = txt; *p != '\0'; p++)
    {
        if (*p == ',')
        {
            *p = '.';
        }
    }
    char *fim;
    double v = strtod(txt, &fim);
    if (fim == txt || *fim != '\0' || !(v >= 0.0 && v <= 1000000.0))
    {
        printf("Valor invalido.\n");
        return 0;
    }
    *dest = (float)v;
    return 1;
}

static int le_campos(Registro *r)
{
    if (!le_texto("Nome: ", r->nome, sizeof r->nome) || r->nome[0] == '\0')
    {
        printf("Nome invalido.\n");
        return 0;
    }
    if (!le_int("Ano: ", 0, 9999, &r->ano))
    {
        return 0;
    }
    if (!le_valor("Valor: ", &r->valor))
    {
        return 0;
    }
    if (!le_texto("Categoria: ", r->categoria, sizeof r->categoria) || r->categoria[0] == '\0')
    {
        printf("Categoria invalida.\n");
        return 0;
    }
    return 1;
}

static void mostra(const Registro *r)
{
    printf("%d | %s | %d | %.2f | %s\n", r->id, r->nome, r->ano, r->valor, r->categoria);
}

static void acao_inserir(Acervo *a, Historico *h)
{
    Registro r = {0};
    if (!le_int("Id: ", 1, INT_MAX, &r.id))
    {
        return;
    }
    if (acervo_obter_id(a, r.id) != NULL)
    {
        printf("Ja existe um registro com o id %d.\n", r.id);
        return;
    }
    if (!le_campos(&r))
    {
        return;
    }
    if (acervo_insere(a, r) != ACERVO_OK)
    {
        printf("Erro de memoria ao inserir.\n");
        return;
    }
    Operacao op = {OP_INSERCAO, r};
    if (historico_registra(h, op) != HISTORICO_OK)
    {
        acervo_remove_id(a, r.id);
        printf("Erro de memoria no historico; insercao cancelada.\n");
        return;
    }
    printf("Inserido. Acervo: %d registros.\n", acervo_tamanho(a));
}

static void acao_remover(Acervo *a, Historico *h)
{
    int id;
    if (!le_int("Id a remover: ", 1, INT_MAX, &id))
    {
        return;
    }
    const Registro *atual = acervo_obter_id(a, id);
    if (atual == NULL)
    {
        printf("Nao existe registro com o id %d.\n", id);
        return;
    }
    Operacao op;
    op.tipo = OP_REMOCAO;
    op.reg = *atual;
    if (acervo_remove_id(a, id) != ACERVO_OK)
    {
        printf("Erro ao remover.\n");
        return;
    }
    if (historico_registra(h, op) != HISTORICO_OK)
    {
        acervo_insere(a, op.reg);
        printf("Erro de memoria no historico; remocao cancelada.\n");
        return;
    }
    printf("Removido: %s. Acervo: %d registros.\n", op.reg.nome, acervo_tamanho(a));
}

static void acao_altera(Acervo *a, Historico *h)
{
    int id;
    if (!le_int("Id a alterar: ", 1, INT_MAX, &id))
    {
        return;
    }
    const Registro *atual = acervo_obter_id(a, id);
    if (atual == NULL)
    {
        printf("Nao existe registro com o id %d.\n", id);
        return;
    }
    Operacao op;
    op.tipo = OP_ALTERACAO;
    op.reg = *atual;
    printf("Registro atual: ");
    mostra(&op.reg);

    Registro novo = {0};
    novo.id = id;
    if (!le_campos(&novo))
    {
        return;
    }
    if (acervo_altera(a, novo) != ACERVO_OK)
    {
        printf("Erro ao alterar.\n");
        return;
    }
    if (historico_registra(h, op) != HISTORICO_OK)
    {
        acervo_altera(a, op.reg);
        printf("Erro de memoria no historico; alteracao cancelada.\n");
        return;
    }
    printf("Alterado.\n");
}

static void acao_desfaz(Acervo *a, Historico *h)
{
    int ret = historico_desfaz(h, a);
    if (ret == HISTORICO_OK)
    {
        printf("Desfeito. Acervo: %d registros; %d operacoes ainda no historico.\n",
               acervo_tamanho(a), historico_tamanho(h));
    }
    else if (ret == HISTORICO_VAZIO)
    {
        printf("Nada para desfazer.\n");
    }
    else
    {
        printf("Erro ao desfazer (codigo %d).\n", ret);
    }
}

static void acao_enfileira(Acervo *a, Triagem *t)
{
    Registro r = {0};
    if (!le_int("Id do candidato: ", 1, INT_MAX, &r.id))
    {
        return;
    }
    if (acervo_obter_id(a, r.id) != NULL)
    {
        printf("Ja existe um registro com o id %d no acervo.\n", r.id);
        return;
    }
    if (!le_campos(&r))
    {
        return;
    }
    if (triagem_enfileira(t, r) != TRIAGEM_OK)
    {
        printf("Erro de memoria ao enfileirar.\n");
        return;
    }
    printf("Candidato na fila. Posicao: %d.\n", triagem_tamanho(t));
}

static void acao_processa(Acervo *a, Historico *h, Triagem *t)
{
    if (triagem_vazia(t))
    {
        printf("A fila esta vazia.\n");
        return;
    }
    char resp[TAM_LINHA];
    while (!triagem_vazia(t))
    {
        printf("\nProximo da fila (%d esperando):\n", triagem_tamanho(t));
        mostra(triagem_frente(t));
        if (!le_texto("[a]provar, [r]ejeitar ou [s]air do processamento? ", resp, sizeof resp))
        {
            return;
        }
        if (resp[0] == 's' || resp[0] == 'S')
        {
            return;
        }
        if (resp[0] != 'a' && resp[0] != 'A' && resp[0] != 'r' && resp[0] != 'R')
        {
            printf("Opcao invalida.\n");
            continue;
        }

        Registro cand;
        if (triagem_desenfileira(t, &cand) != TRIAGEM_OK)
        {
            return;
        }
        if (resp[0] == 'r' || resp[0] == 'R')
        {
            printf("Rejeitado: %s (descartado).\n", cand.nome);
            continue;
        }
        if (acervo_obter_id(a, cand.id) != NULL)
        {
            printf("O id %d ja existe no acervo: candidato descartado.\n", cand.id);
            continue;
        }
        if (acervo_insere(a, cand) != ACERVO_OK)
        {
            printf("Erro de memoria ao aprovar.\n");
            return;
        }
        Operacao op = {OP_INSERCAO, cand};
        if (historico_registra(h, op) != HISTORICO_OK)
        {
            acervo_remove_id(a, cand.id);
            printf("Erro de memoria no historico; aprovacao cancelada.\n");
            return;
        }
        printf("Aprovado: %s. Acervo: %d registros.\n", cand.nome, acervo_tamanho(a));
    }
    printf("\nFila processada.\n");
}

static void acao_lista(const Acervo *a)
{
    int limite;
    if (!le_int("Quantos registros listar (0 = todos)? ", 0, INT_MAX, &limite))
    {
        return;
    }
    acervo_imprime(a, limite);
}

static void acao_consulta(const Acervo *a)
{
    int id;
    if (!le_int("Id a consultar: ", 1, INT_MAX, &id))
    {
        return;
    }
    const Registro *r = acervo_obter_id(a, id);
    if (r == NULL)
    {
        printf("Nao existe registro com o id %d.\n", id);
        return;
    }
    mostra(r);
}

static int le_criterio(Criterio *c)
{
    int v;
    printf("Criterio: 0) id  1) nome  2) ano  3) valor\n");
    if (!le_int("Criterio: ", 0, CRITERIO_QTD - 1, &v))
    {
        return 0;
    }
    *c = (Criterio)v;
    return 1;
}

static void acao_ordena(Acervo *a)
{
    static const char *nomes[] = {"selecao",
                                  "bolha",
                                  "insercao",
                                  "merge",
                                  "merge na lista",
                                  "quicksort (pivo primeiro elemento)",
                                  "quicksort (pivo mediana de tres)"};
    int metodo;
    printf("Metodo: 0) selecao  1) bolha  2) insercao  3) merge  4) merge na lista\n");
    printf("        5) quicksort - pivo primeiro elemento  6) quicksort - pivo mediana de tres\n");
    if (!le_int("Metodo: ", 0, 6, &metodo))
    {
        return;
    }
    Criterio c;
    if (!le_criterio(&c))
    {
        return;
    }
    Metricas m;
    switch (metodo)
    {
    case 0:
        m = acervo_ordena_selecao(a, c);
        break;
    case 1:
        m = acervo_ordena_bolha(a, c);
        break;
    case 2:
        m = acervo_ordena_insercao(a, c);
        break;
    case 3:
        m = acervo_ordena_merge(a, c);
        break;
    case 4:
        m = acervo_ordena_merge_lista(a, c);
        break;
    case 5:
        m = acervo_ordena_quick(a, c, PIVO_PRIMEIRO);
        break;
    default:
        m = acervo_ordena_quick(a, c, PIVO_MEDIANA3);
        break;
    }
    if (m.erro != ORDENA_OK)
    {
        printf("Erro ao ordenar (codigo %d).\n", m.erro);
        return;
    }
    printf("%s por %s: C(n) = %lld | M(n) = %lld | memoria aux = %zu bytes | %.3f ms | %s\n",
           nomes[metodo], criterio_nome(c), m.comparacoes, m.movimentacoes, m.memoria_aux,
           m.tempo_ms, acervo_esta_ordenado(a, c) ? "ordem conferida" : "FORA DE ORDEM");
    if (metodo >= 5)
    {
        printf("profundidade maxima da recursao: %d\n", m.profundidade_max);
    }
}

static void acao_bateria(void)
{
    Criterio c;
    if (!le_criterio(&c))
    {
        return;
    }
    bateria_executa(ARQUIVO_ACERVO, c);
}

static void menu(Acervo *a, Historico *h, Triagem *t)
{
    for (;;)
    {
        if (feof(stdin))
        {
            return;
        }
        printf("\n===== MENU (acervo: %d | historico: %d | fila: %d) =====\n",
               acervo_tamanho(a), historico_tamanho(h), triagem_tamanho(t));
        printf("1) Inserir registro\n");
        printf("2) Remover por id\n");
        printf("3) Alterar registro\n");
        printf("4) Desfazer\n");
        printf("5) Enfileirar candidato\n");
        printf("6) Processar a fila\n");
        printf("7) Listar\n");
        printf("8) Consultar por id\n");
        printf("9) Ordenar o acervo\n");
        printf("10) Bateria completa (tabela da curva de crescimento)\n");
        printf("11) Comparar mergesort x quicksort (E6)\n");
        printf("12) Validar quicksort (E6)\n");
        printf("0) Sair\n");

        int opcao;
        if (!le_int("Opcao: ", 0, 12, &opcao))
        {
            continue;
        }
        switch (opcao)
        {
        case 1:
            acao_inserir(a, h);
            break;
        case 2:
            acao_remover(a, h);
            break;
        case 3:
            acao_altera(a, h);
            break;
        case 4:
            acao_desfaz(a, h);
            break;
        case 5:
            acao_enfileira(a, t);
            break;
        case 6:
            acao_processa(a, h, t);
            break;
        case 7:
            acao_lista(a);
            break;
        case 8:
            acao_consulta(a);
            break;
        case 9:
            acao_ordena(a);
            break;
        case 10:
            acao_bateria();
            break;
        case 11:
            /* le o acervo.txt de novo, nao usa o do menu */
            comparacao_executa(ARQUIVO_ACERVO, COMPARACAO_CRITERIO);
            break;
        case 12:
            comparacao_valida(ARQUIVO_ACERVO);
            break;
        case 0:
            return;
        }
    }
}

int menu_executa(int argc, char *argv[])
{
    /* ./acervo --bateria [criterio]: roda so a bateria, sem o menu. */
    if (argc > 1 && strcmp(argv[1], "--bateria") == 0)
    {
        int crit = (argc > 2) ? atoi(argv[2]) : CRIT_NOME;
        if (crit < 0 || crit >= CRITERIO_QTD)
        {
            crit = CRIT_NOME;
        }
        int ret = bateria_executa(ARQUIVO_ACERVO, (Criterio)crit);
        printf("\nnos vivos -- acervo: %ld\n", acervo_nos_vivos());
        return ret;
    }

    /* E6: --compara [criterio] roda a opcao 11 e --valida a opcao 12 */
    if (argc > 1 && strcmp(argv[1], "--compara") == 0)
    {
        int crit = (argc > 2) ? atoi(argv[2]) : COMPARACAO_CRITERIO;
        if (crit < 0 || crit >= CRITERIO_QTD)
        {
            crit = COMPARACAO_CRITERIO;
        }
        int ret = comparacao_executa(ARQUIVO_ACERVO, (Criterio)crit);
        printf("\nnos vivos -- acervo: %ld\n", acervo_nos_vivos());
        return ret;
    }
    if (argc > 1 && strcmp(argv[1], "--valida") == 0)
    {
        int ret = comparacao_valida(ARQUIVO_ACERVO);
        printf("\nnos vivos -- acervo: %ld\n", acervo_nos_vivos());
        return ret;
    }

    Acervo *a = acervo_carrega(ARQUIVO_ACERVO);
    Historico *h = historico_cria();
    Triagem *t = triagem_cria();
    int erro = 0;

    if (a == NULL || h == NULL || t == NULL)
    {
        printf("Erro ao iniciar (o acervo.txt esta na pasta?).\n");
        erro = 1;
    }
    else
    {
        printf("Acervo carregado: %d registros.\n", acervo_tamanho(a));
        menu(a, h, t);
    }

    historico_destroi(h);
    triagem_destroi(t);
    acervo_destroi(a);

    printf("\n");
    printf("nos vivos -- acervo: %ld | historico: %ld | triagem: %ld\n",
           acervo_nos_vivos(), historico_nos_vivos(), triagem_nos_vivos());
    return erro;
}
