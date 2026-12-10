# E3 — Pilha de Histórico e Fila de Triagem

## Integrantes

- João Pedro Cândido Calassa (202303344)
- Silvestre Ramos Carvalho Neto (202600934)
- Luiz Henrique Couto Carneiro (202603055)

## (a) Implementação escolhida para a fila

Escolhemos a **fila encadeada**, com os ponteiros `frente` e `fim`. Os motivos:

- A fila cresce conforme chegam candidatos, sem capacidade máxima e sem realocar um vetor.
- `triagem_enfileira` e `triagem_desenfileira` são O(1), pois não percorrem os elementos.
- Cada candidato é um nó, então `triagem_nos_vivos` é atualizado naturalmente a cada inserção ou remoção.
- Segue a mesma técnica do acervo e da pilha de histórico.

Como desvantagem, cada nó exige um `malloc` e um ponteiro extra; um vetor circular evitaria isso, mas teria capacidade fixa. O principal cuidado está em `triagem_desenfileira`: quando sai o último elemento, `frente` e `fim` precisam virar `NULL`. Caso contrário, `fim` apontaria para um nó já liberado e a próxima inserção escreveria em memória devolvida.

## (b) Complexidade das operações

Consideramos `n` a quantidade de registros no acervo, `k` a de operações no histórico e `m` a de candidatos na fila. Pior caso:

| Operação | Complexidade | Justificativa |
|---|:---:|---|
| `historico_cria` | O(1) | Aloca a estrutura e zera os campos. |
| `historico_destroi` | O(k) | Libera cada um dos k nós. |
| `historico_registra` | O(1) | Liga um nó novo ao topo. |
| `historico_desfaz` | O(n) | Tirar do topo é O(1), mas o inverso no acervo busca o id (O(n)). |
| `historico_tamanho` | O(1) | Devolve o contador. |
| `historico_vazio` | O(1) | Compara o topo com `NULL`. |
| `historico_nos_vivos` | O(1) | Devolve o contador estático. |
| `triagem_cria` | O(1) | Aloca a estrutura e zera ponteiros e contador. |
| `triagem_destroi` | O(m) | Libera cada um dos m nós. |
| `triagem_enfileira` | O(1) | Liga o nó ao `fim`, sem percorrer. |
| `triagem_desenfileira` | O(1) | Tira a `frente` e ajusta os ponteiros. |
| `triagem_frente` | O(1) | Devolve o registro da `frente`. |
| `triagem_tamanho` | O(1) | Devolve o contador. |
| `triagem_vazia` | O(1) | Compara a `frente` com `NULL`. |
| `triagem_nos_vivos` | O(1) | Devolve o contador estático. |
| `acervo_obter_id` | O(n) | Percorre a lista até achar o id. |
| `acervo_altera` | O(n) | Busca o id e sobrescreve o registro. |

O custo de `historico_desfaz` é o do caminho inteiro: retirar a operação do topo da pilha é O(1), mas aplicar o inverso chama o acervo. Desfazer uma inserção usa `acervo_remove_id` e desfazer uma alteração usa `acervo_altera`, ambos O(n); desfazer uma remoção usa `acervo_insere`, que é O(1). No programa, remover, alterar e aprovar também custam O(n), porque o `main.c` busca o id no acervo antes de agir.

### Decisões de implementação

- **Cópia dos registros:** o histórico guarda uma cópia do registro, e não um ponteiro, para recuperar os dados originais depois de uma alteração ou remoção.
- **Desfazer:** a operação é retirada do histórico sem gerar uma nova anotação, para que a pilha possa esvaziar.
- **Aprovação:** é tratada como uma inserção no acervo, anotada no histórico e, portanto, pode ser desfeita.
- **IDs repetidos:** são verificados para que o desfazer não remova um registro diferente do que foi inserido.
- **Restauração:** um registro removido volta ao final da lista, porque `acervo_insere` insere no fim.
- **Persistência:** as alterações ficam apenas em memória e não são gravadas no `acervo.txt`.

## (c) Divisão de tarefas

**João Pedro Cândido Calassa:**   
- Pilha de histórico (`historico.h` e `historico.c`).
- No `main.c`, as opções de inserir, remover, alterar e desfazer, que anotam as operações no histórico.
- Execução dos testes e verificação de memória com o Valgrind.
- `README.md`.

**Silvestre Ramos Carvalho Neto:**   
- Fila encadeada de triagem (`triagem.h` e `triagem.c`).
- No `main.c`, as opções de enfileirar candidato e processar a fila.
- Justificativa da escolha da fila e tabela de complexidade.

**Luiz Henrique Couto Carneiro:**   
- Funções `acervo_obter_id` e `acervo_altera` em `acervo_lista.c`.
- Estrutura do menu (`main.c`): as opções de listar e consultar por id, o tratamento de entradas inválidas e a liberação da memória ao sair.
- Revisão do código da pilha e da fila antes da entrega.
- `Makefile`.

## (d) Uso de ferramentas de IA generativa

Utilizamos o Claude, da Anthropic, como apoio durante o desenvolvimento do trabalho.

A IA foi utilizada como recurso complementar de aprendizagem, auxiliando na compreensão das decisões tomadas durante o desenvolvimento da Pilha de Histórico e Fila de Triagem.