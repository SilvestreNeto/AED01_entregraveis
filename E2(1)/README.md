# E2 — TAD Acervo utilizando Lista Encadeada

## Integrantes

- João Pedro Cândido Calassa (202303344)
- Silvestre Ramos Carvalho Neto (202600934)
- Luiz Henrique Couto Carneiro (202603055)

## (a) Complexidade das operações

Considere `n` como a quantidade de registros armazenados no acervo. A tabela abaixo apresenta a complexidade de cada operação no pior caso, acompanhada de uma breve explicação.

| Operação | Complexidade | Explicação |
|---|:---:|---|
| `acervo_cria` | O(1) | Cria o acervo e inicializa os ponteiros e o contador de registros. |
| `acervo_carrega` | O(n) | Lê os registros do arquivo e os adiciona à lista. Como cada inserção é O(1), o tempo total depende da quantidade de registros. |
| `acervo_destroi` | O(n) | Percorre a lista e libera a memória de cada nó. |
| `acervo_tamanho` | O(1) | Retorna o contador de registros sem precisar percorrer a lista. |
| `acervo_insere` | O(1) | Insere um novo registro no final da lista utilizando o ponteiro `fim`. |
| `acervo_busca_nome` | O(n) | Percorre a lista procurando o nome informado. No pior caso, verifica todos os nós. |
| `acervo_obter` | O(n) | Percorre a lista desde o início até chegar à posição desejada. |
| `acervo_imprime` | O(n) | Percorre os registros para imprimi-los, podendo chegar ao final da lista, dependendo do limite informado. |
| `acervo_media_valor` | O(n) | Percorre todos os registros para somar os valores e calcular a média. |
| `acervo_remove_id` | O(n) | Percorre a lista procurando o ID, podendo ir até o fim; ao encontrar, ajusta os ponteiros e remove o nó em tempo constante. |
| `acervo_nos_vivos` | O(1) | Retorna um contador estático atualizado conforme os nós são alocados e liberados. |

### Decisões tomadas durante a implementação

Adotamos as seguintes decisões:

- **Posições:** começam em `0`.
- **Ponteiros nulos e acervo vazio:** quando o acervo é `NULL`, `acervo_busca_nome` retorna `-1`, `acervo_obter` retorna `NULL` e `acervo_media_valor` retorna `0`. As funções `acervo_imprime` e `acervo_destroi` não fazem nada, enquanto as funções que retornam códigos de erro utilizam `ACERVO_ERRO_PONTEIRO`. Além disso, `acervo_busca_nome` retorna `-1` quando o nome informado é `NULL`, e `acervo_media_valor` retorna `0` quando o acervo está vazio.
- **Remoção por ID:** se o registro não for encontrado, `acervo_remove_id` retorna `ACERVO_NAO_ENCONTRADO` (`-3`). Essa constante foi adicionada ao arquivo `acervo.h`.
- **Leitura do arquivo:** `acervo_carrega` retorna `NULL` se o arquivo não existir ou se o caminho for `NULL`. Linhas vazias ou malformadas são ignoradas, e nomes maiores que 79 bytes são cortados para caber no campo `nome[80]`.
- **Impressão:** quando o limite informado a `acervo_imprime` é menor ou igual a zero, todos os registros são impressos.

### Alterações no arquivo `acervo.txt`

Em relação ao E1, fizemos algumas alterações no arquivo `acervo.txt`, mantendo os mesmos IDs da amostra original.

Foram substituídos 12 jogos com nomes maiores que 79 bytes e 14 registros que eram cópias exatas de outros registros. No lugar deles, foram utilizados jogos do mesmo gênero, sorteados da base de dados. Também removemos um caractere invisível (U+200B) presente no arquivo.

Essas alterações foram feitas para adequar os dados aos limites da estrutura utilizada e evitar cópias exatas de registros na amostra.

## (b) Contribuição de cada integrante

- **João Pedro Cândido Calassa:**
  - No arquivo `acervo_lista.c`: implementação da estrutura do nó e da `struct acervo`, além das funções `acervo_cria`, `acervo_destroi`, `acervo_nos_vivos`, `acervo_tamanho`, `acervo_insere` e `acervo_carrega`.
  - Configuração do ambiente de desenvolvimento e redação do README.

- **Silvestre Ramos Carvalho Neto:**
  - No arquivo `acervo_lista.c`: implementação das funções `acervo_busca_nome`, `acervo_obter` e `acervo_remove_id`.
  - Constante `ACERVO_NAO_ENCONTRADO` no `acervo.h`, a tabela de complexidade das operações e o `Makefile`.

- **Luiz Henrique Couto Carneiro:**
  - No arquivo `acervo_lista.c`: implementação das funções `acervo_imprime` e `acervo_media_valor`, e revisão do tratamento de ponteiros nulos e de acervo vazio nas demais funções.
  - Desenvolvimento do `main.c`, que demonstra as operações do TAD, execução dos testes e conferência da memória com `acervo_nos_vivos`.
  - Revisão do `acervo.txt` (nomes maiores que 79 bytes, registros repetidos e o caractere invisível).

## (c) Uso de ferramentas de inteligência artificial generativa

Utilizamos o Claude, da Anthropic, como apoio durante o desenvolvimento do trabalho.

A IA foi utilizada como recurso complementar de aprendizagem, auxiliando na compreensão das decisões tomadas durante o desenvolvimento do TAD Acervo.
