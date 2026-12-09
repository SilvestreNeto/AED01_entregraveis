/* acervo.h -- E8 - Sistema integrado. */
#ifndef ACERVO_H
#define ACERVO_H

#define ACERVO_OK 0
#define ACERVO_ERRO_PONTEIRO -1
#define ACERVO_ERRO_MEMORIA -2
#define ACERVO_NAO_ENCONTRADO -3

typedef struct
{
    int id;
    char nome[80];
    int ano;
    float valor;
    char categoria[40];
} Registro;

typedef struct acervo Acervo;

Acervo *acervo_cria(void);
Acervo *acervo_carrega(const char *caminho);
void acervo_destroi(Acervo *a);
int acervo_tamanho(const Acervo *a);
int acervo_insere(Acervo *a, Registro r);
int acervo_busca_nome(const Acervo *a, const char *nome);
const Registro *acervo_obter(const Acervo *a, int pos);
void acervo_imprime(const Acervo *a, int limite);
float acervo_media_valor(const Acervo *a);
int acervo_remove_id(Acervo *a, int id);
long acervo_nos_vivos(void);
const Registro *acervo_obter_id(const Acervo *a, int id);
int acervo_altera(Acervo *a, Registro r);
int acervo_exporta(const Acervo *a, Registro *destino, int max);

/* E7: guarda o endereco de cada no em um vetor, para o acervo_obter ir direto
 * na posicao. Inserir ou remover apaga o indice, ai tem que chamar de novo. */
int acervo_indexa(Acervo *a);

/* E8: imprime os registros cuja categoria e igual a informada, sem
 * diferenciar maiusculas de minusculas. Devolve quantos imprimiu. */
int acervo_filtra_categoria(const Acervo *a, const char *categoria);

/* E8: maior id do acervo (0 se estiver vazio). */
int acervo_maior_id(const Acervo *a);

#endif
