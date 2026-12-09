/* menu.c -- E8 - Sistema integrado.
 *
 * Junta os modulos dos entregaveis num menu so:
 *   acervo (lista duplamente encadeada, E2), pilha de historico e fila de
 *   triagem (E3), ordenacao (E5 e E6), busca (E7) e experimento (E8).
 *
 * O sistema guarda se o acervo esta ordenado por nome (campo
 * ordenado_por_nome). A busca binaria so roda nesse estado. Toda operacao
 * que pode tirar o acervo de ordem atualiza o campo.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "acervo.h"
#include "historico.h"
#include "triagem.h"
#include "ordenacao.h"
#include "busca.h"
#include "experimento.h"
#include "menu.h"

#define TAM_LINHA 256

typedef struct
{
    Acervo *acervo;
    Historico *historico;
    Triagem *triagem;
    int ordenado_por_nome; /* 1 se o acervo esta em ordem de nome */
    int proximo_id;        /* id dado ao proximo registro inserido */
} Sistema;

/* ------------------------------------------------------- leitura */

/* Le uma linha inteira. Devolve 0 so no fim da entrada (EOF). */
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

static int converte_int(const char *txt, int minimo, int maximo, int *dest)
{
    char *fim;
    long v = strtol(txt, &fim, 10);
    if (fim == txt || *fim != '\0' || v < minimo || v > maximo)
    {
        return 0;
    }
    *dest = (int)v;
    return 1;
}

static int converte_valor(char *txt, float *dest)
{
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
        return 0;
    }
    *dest = (float)v;
    return 1;
}

static int le_int(const char *prompt, int minimo, int maximo, int *dest)
{
    char txt[TAM_LINHA];
    if (!le_texto(prompt, txt, sizeof txt))
    {
        return 0;
    }
    if (!converte_int(txt, minimo, maximo, dest))
    {
        printf("Valor invalido.\n");
        return 0;
    }
    return 1;
}

/* Texto que vai para um campo do registro: nao pode ser vazio nem ter ';',
 * que e o separador do acervo.txt. */
static int texto_valido(const char *txt, size_t tam)
{
    return txt[0] != '\0' && strlen(txt) < tam && strchr(txt, ';') == NULL;
}

/* Le os campos de um registro. Com atual != NULL, linha vazia mantem o
 * valor atual (usado na alteracao). */
static int le_campos(Registro *r, const Registro *atual)
{
    char txt[TAM_LINHA];
    char prompt[TAM_LINHA];

    snprintf(prompt, sizeof prompt, atual ? "Nome [%.60s]: " : "Nome: ", atual ? atual->nome : "");
    if (!le_texto(prompt, txt, sizeof txt))
        return 0;
    if (atual && txt[0] == '\0')
        strcpy(r->nome, atual->nome);
    else if (texto_valido(txt, sizeof r->nome))
        strcpy(r->nome, txt);
    else
    {
        printf("Nome invalido (vazio, com mais de 79 letras ou com ';').\n");
        return 0;
    }

    snprintf(prompt, sizeof prompt, atual ? "Ano [%d]: " : "Ano: ", atual ? atual->ano : 0);
    if (!le_texto(prompt, txt, sizeof txt))
        return 0;
    if (atual && txt[0] == '\0')
        r->ano = atual->ano;
    else if (!converte_int(txt, 1950, 2100, &r->ano))
    {
        printf("Ano invalido (use de 1950 a 2100).\n");
        return 0;
    }

    snprintf(prompt, sizeof prompt, atual ? "Valor [%.2f]: " : "Valor: ", atual ? atual->valor : 0.0f);
    if (!le_texto(prompt, txt, sizeof txt))
        return 0;
    if (atual && txt[0] == '\0')
        r->valor = atual->valor;
    else if (!converte_valor(txt, &r->valor))
    {
        printf("Valor invalido.\n");
        return 0;
    }

    snprintf(prompt, sizeof prompt, atual ? "Categoria [%.39s]: " : "Categoria: ",
             atual ? atual->categoria : "");
    if (!le_texto(prompt, txt, sizeof txt))
        return 0;
    if (atual && txt[0] == '\0')
        strcpy(r->categoria, atual->categoria);
    else if (texto_valido(txt, sizeof r->categoria))
        strcpy(r->categoria, txt);
    else
    {
        printf("Categoria invalida.\n");
        return 0;
    }
    return 1;
}

static int confirma(const char *pergunta)
{
    char txt[TAM_LINHA];
    if (!le_texto(pergunta, txt, sizeof txt))
    {
        return 0;
    }
    return txt[0] == 's' || txt[0] == 'S';
}

static void mostra(const Registro *r)
{
    printf("%d | %s | %d | %.2f | %s\n", r->id, r->nome, r->ano, r->valor, r->categoria);
}

/* Confere de novo a ordem por nome. Chamada depois de toda operacao que
 * pode tirar o acervo de ordem (inserir, aprovar, alterar, desfazer,
 * ordenar). Usa ordena_compara direto, entao nao conta em C(n). */
static void atualiza_ordem(Sistema *s)
{
    s->ordenado_por_nome = acervo_esta_ordenado(s->acervo, CRIT_NOME);
}

/* ------------------------------------------------------- opcoes */

static void acao_listar(const Sistema *s)
{
    int limite;
    if (!le_int("Quantos registros listar (0 = todos)? ", 0, INT_MAX, &limite))
    {
        return;
    }
    printf("id | nome | ano | valor | categoria\n");
    acervo_imprime(s->acervo, limite);
    printf("(%d registros no acervo)\n", acervo_tamanho(s->acervo));
}

static void acao_filtrar(const Sistema *s)
{
    char cat[TAM_LINHA];
    if (!le_texto("Categoria (ex.: Action, Racing, Sports): ", cat, sizeof cat) || cat[0] == '\0')
    {
        printf("Categoria invalida.\n");
        return;
    }
    int achados = acervo_filtra_categoria(s->acervo, cat);
    if (achados == 0)
    {
        printf("Nenhum registro na categoria \"%s\".\n", cat);
    }
    else
    {
        printf("(%d registros na categoria \"%s\")\n", achados, cat);
    }
}

/* Ordena por nome com o mergesort (o metodo estavel, escolhido no E7). */
static int ordena_por_nome(Sistema *s)
{
    Metricas m = acervo_ordena_merge(s->acervo, CRIT_NOME);
    if (m.erro != ORDENA_OK)
    {
        printf("Erro ao ordenar.\n");
        return 0;
    }
    atualiza_ordem(s);
    printf("Mergesort por nome: C(n) = %lld | M(n) = %lld | %.3f ms\n", m.comparacoes,
           m.movimentacoes, m.tempo_ms);
    return s->ordenado_por_nome;
}

static void acao_buscar(Sistema *s)
{
    int tipo;
    printf("1) Sequencial  2) Binaria\n");
    if (!le_int("Tipo de busca: ", 1, 2, &tipo))
    {
        return;
    }
    if (tipo == 2 && !s->ordenado_por_nome)
    {
        printf("A busca binaria precisa do acervo ordenado por nome, e ele nao esta.\n");
        if (!confirma("Ordenar agora por nome com o mergesort? (s/n) ") || !ordena_por_nome(s))
        {
            printf("Busca cancelada.\n");
            return;
        }
    }
    char nome[TAM_LINHA];
    if (!le_texto("Nome: ", nome, sizeof nome) || nome[0] == '\0')
    {
        printf("Nome invalido.\n");
        return;
    }

    ResultadoBusca r;
    if (tipo == 1)
    {
        r = acervo_busca_sequencial(s->acervo, nome);
    }
    else
    {
        /* o indice deixa a binaria ir direto ao meio da lista */
        if (acervo_indexa(s->acervo) != ACERVO_OK)
        {
            printf("Sem memoria para o indice.\n");
            return;
        }
        r = acervo_busca_binaria(s->acervo, nome);
    }

    if (r.posicao >= 0)
    {
        printf("Encontrado na posicao %d: ", r.posicao);
        mostra(acervo_obter(s->acervo, r.posicao));
    }
    else
    {
        printf("Nao encontrado.\n");
    }
    printf("Acessos (%s): %ld\n", tipo == 1 ? "sequencial" : "binaria", r.acessos);
}

static void acao_inserir(Sistema *s)
{
    Registro r = {0};
    r.id = s->proximo_id;
    printf("Novo registro (id %d). Ele entra na fila de triagem.\n", r.id);
    if (!le_campos(&r, NULL))
    {
        return;
    }
    if (triagem_enfileira(s->triagem, r) != TRIAGEM_OK)
    {
        printf("Erro de memoria ao enfileirar.\n");
        return;
    }
    s->proximo_id++;
    printf("Na fila de triagem. Posicao: %d.\n", triagem_tamanho(s->triagem));
}

static void acao_processar(Sistema *s)
{
    if (triagem_vazia(s->triagem))
    {
        printf("A fila de triagem esta vazia.\n");
        return;
    }
    char resp[TAM_LINHA];
    while (!triagem_vazia(s->triagem))
    {
        printf("\nProximo da fila (%d esperando):\n", triagem_tamanho(s->triagem));
        mostra(triagem_frente(s->triagem));
        if (!le_texto("[a]provar, [r]ejeitar ou [s]air? ", resp, sizeof resp))
        {
            return;
        }
        char c = resp[0];
        if (c == 's' || c == 'S')
        {
            return;
        }
        if (c != 'a' && c != 'A' && c != 'r' && c != 'R')
        {
            printf("Opcao invalida.\n");
            continue;
        }

        Registro cand;
        if (triagem_desenfileira(s->triagem, &cand) != TRIAGEM_OK)
        {
            return;
        }
        if (c == 'r' || c == 'R')
        {
            printf("Rejeitado: %s.\n", cand.nome);
            continue;
        }
        if (acervo_obter_id(s->acervo, cand.id) != NULL)
        {
            printf("O id %d ja existe no acervo: candidato descartado.\n", cand.id);
            continue;
        }
        if (acervo_insere(s->acervo, cand) != ACERVO_OK)
        {
            printf("Erro de memoria ao aprovar.\n");
            return;
        }
        Operacao op = {OP_INSERCAO, cand};
        if (historico_registra(s->historico, op) != HISTORICO_OK)
        {
            acervo_remove_id(s->acervo, cand.id);
            printf("Erro de memoria no historico; aprovacao cancelada.\n");
            return;
        }
        atualiza_ordem(s);
        printf("Aprovado: %s. Acervo: %d registros.\n", cand.nome, acervo_tamanho(s->acervo));
    }
    printf("\nFila processada.\n");
}

static void acao_remover(Sistema *s)
{
    int id;
    if (!le_int("Id a remover: ", 1, INT_MAX, &id))
    {
        return;
    }
    const Registro *atual = acervo_obter_id(s->acervo, id);
    if (atual == NULL)
    {
        printf("Nao existe registro com o id %d.\n", id);
        return;
    }
    Operacao op = {OP_REMOCAO, *atual};
    if (acervo_remove_id(s->acervo, id) != ACERVO_OK)
    {
        printf("Erro ao remover.\n");
        return;
    }
    if (historico_registra(s->historico, op) != HISTORICO_OK)
    {
        acervo_insere(s->acervo, op.reg);
        atualiza_ordem(s);
        printf("Erro de memoria no historico; remocao cancelada.\n");
        return;
    }
    /* tirar um registro nao muda a ordem dos outros */
    printf("Removido: %s. Acervo: %d registros.\n", op.reg.nome, acervo_tamanho(s->acervo));
}

static void acao_alterar(Sistema *s)
{
    int id;
    if (!le_int("Id a alterar: ", 1, INT_MAX, &id))
    {
        return;
    }
    const Registro *atual = acervo_obter_id(s->acervo, id);
    if (atual == NULL)
    {
        printf("Nao existe registro com o id %d.\n", id);
        return;
    }
    Operacao op = {OP_ALTERACAO, *atual};
    printf("Registro atual: ");
    mostra(&op.reg);
    printf("(Enter mantem o valor entre colchetes.)\n");

    Registro novo = {0};
    novo.id = id;
    if (!le_campos(&novo, &op.reg))
    {
        return;
    }
    if (strcmp(novo.nome, op.reg.nome) == 0 && novo.ano == op.reg.ano &&
        novo.valor == op.reg.valor && strcmp(novo.categoria, op.reg.categoria) == 0)
    {
        printf("Nenhum campo mudou; nada foi registrado no historico.\n");
        return;
    }
    if (acervo_altera(s->acervo, novo) != ACERVO_OK)
    {
        printf("Erro ao alterar.\n");
        return;
    }
    if (historico_registra(s->historico, op) != HISTORICO_OK)
    {
        acervo_altera(s->acervo, op.reg);
        printf("Erro de memoria no historico; alteracao cancelada.\n");
        return;
    }
    if (strcmp(novo.nome, op.reg.nome) != 0)
    {
        atualiza_ordem(s); /* so a troca de nome mexe na ordem por nome */
    }
    printf("Alterado.\n");
}

static void acao_desfazer(Sistema *s)
{
    int ret = historico_desfaz(s->historico, s->acervo);
    if (ret == HISTORICO_OK)
    {
        atualiza_ordem(s);
        printf("Desfeito. Acervo: %d registros; %d operacoes ainda no historico.\n",
               acervo_tamanho(s->acervo), historico_tamanho(s->historico));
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

static void acao_ordenar(Sistema *s)
{
    static const Criterio CRITERIOS[] = {CRIT_NOME, CRIT_ANO, CRIT_VALOR};
    static const char *METODOS[] = {"selecao", "bolha", "insercao", "mergesort",
                                    "quicksort (pivo mediana de tres)"};
    int c, metodo;
    printf("Criterio: 1) nome  2) ano  3) valor\n");
    if (!le_int("Criterio: ", 1, 3, &c))
    {
        return;
    }
    printf("Metodo: 1) selecao  2) bolha  3) insercao  4) mergesort  5) quicksort\n");
    if (!le_int("Metodo: ", 1, 5, &metodo))
    {
        return;
    }
    Criterio crit = CRITERIOS[c - 1];
    Metricas m;
    switch (metodo)
    {
    case 1:
        m = acervo_ordena_selecao(s->acervo, crit);
        break;
    case 2:
        m = acervo_ordena_bolha(s->acervo, crit);
        break;
    case 3:
        m = acervo_ordena_insercao(s->acervo, crit);
        break;
    case 4:
        m = acervo_ordena_merge(s->acervo, crit);
        break;
    default:
        m = acervo_ordena_quick(s->acervo, crit, PIVO_MEDIANA3);
        break;
    }
    if (m.erro != ORDENA_OK)
    {
        printf("Erro ao ordenar (codigo %d).\n", m.erro);
        return;
    }
    atualiza_ordem(s);
    printf("%s por %s: C(n) = %lld | M(n) = %lld | tempo = %.3f ms | %s\n", METODOS[metodo - 1],
           criterio_nome(crit), m.comparacoes, m.movimentacoes, m.tempo_ms,
           acervo_esta_ordenado(s->acervo, crit) ? "ordem conferida" : "FORA DE ORDEM");
}

static void acao_experimento(void)
{
    /* le o acervo.txt de novo: o acervo do menu nao muda */
    experimento_executa(ARQUIVO_ACERVO);
}

/* ------------------------------------------------------- menu */

static void menu(Sistema *s)
{
    for (;;)
    {
        printf("\n===== ACERVO DE JOGOS | %d registros | ordenado por nome: %s | "
               "historico: %d | fila: %d =====\n",
               acervo_tamanho(s->acervo), s->ordenado_por_nome ? "sim" : "nao",
               historico_tamanho(s->historico), triagem_tamanho(s->triagem));
        printf(" 1) Listar\n");
        printf(" 2) Filtrar por categoria\n");
        printf(" 3) Buscar por nome\n");
        printf(" 4) Inserir (entra na fila de triagem)\n");
        printf(" 5) Processar a triagem\n");
        printf(" 6) Remover\n");
        printf(" 7) Alterar\n");
        printf(" 8) Desfazer\n");
        printf(" 9) Ordenar\n");
        printf("10) Executar experimento\n");
        printf(" 0) Sair\n");

        char txt[TAM_LINHA];
        int opcao;
        if (!le_texto("Opcao: ", txt, sizeof txt))
        {
            return; /* fim da entrada: sai liberando tudo */
        }
        if (!converte_int(txt, 0, 10, &opcao))
        {
            printf("Opcao invalida.\n");
            continue;
        }
        switch (opcao)
        {
        case 1:
            acao_listar(s);
            break;
        case 2:
            acao_filtrar(s);
            break;
        case 3:
            acao_buscar(s);
            break;
        case 4:
            acao_inserir(s);
            break;
        case 5:
            acao_processar(s);
            break;
        case 6:
            acao_remover(s);
            break;
        case 7:
            acao_alterar(s);
            break;
        case 8:
            acao_desfazer(s);
            break;
        case 9:
            acao_ordenar(s);
            break;
        case 10:
            acao_experimento();
            break;
        case 0:
            return;
        }
        if (feof(stdin))
        {
            return;
        }
    }
}

int menu_executa(void)
{
    Sistema s;
    s.acervo = acervo_carrega(ARQUIVO_ACERVO);
    s.historico = historico_cria();
    s.triagem = triagem_cria();
    int erro = 0;

    if (s.acervo == NULL || s.historico == NULL || s.triagem == NULL)
    {
        printf("Erro ao iniciar (o %s esta na pasta?).\n", ARQUIVO_ACERVO);
        erro = 1;
    }
    else
    {
        atualiza_ordem(&s);
        s.proximo_id = acervo_maior_id(s.acervo) + 1;
        printf("Acervo carregado: %d registros.\n", acervo_tamanho(s.acervo));
        menu(&s);
    }

    historico_destroi(s.historico);
    triagem_destroi(s.triagem);
    acervo_destroi(s.acervo);

    printf("\nMemoria liberada. Nos vivos -- acervo: %ld | historico: %ld | triagem: %ld\n",
           acervo_nos_vivos(), historico_nos_vivos(), triagem_nos_vivos());
    return erro;
}
