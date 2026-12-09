# E8 — Sistema integrado e relatório de desempenho

## Integrantes

- João Pedro Cândido Calassa (202303344)
- Silvestre Ramos Carvalho Neto (202600934)
- Luiz Henrique Couto Carneiro (202603055)

## Como compilar e executar

```
make                  # compila com gcc -Wall -Wextra -std=c11 -O0, sem avisos
./acervo              # abre o menu
make experimento      # o mesmo que ./acervo --experimento (opção 10 sem o menu)
make graficos         # python3 graficos.py: gera figuras/G1 a G5 a partir dos CSV
make relatorio        # gera relatorio.pdf a partir dos CSV e das figuras
make zip              # gera o E8.zip
```

O `graficos.py` precisa do matplotlib (`pip install matplotlib`). O `relatorio/gera_relatorio.py` monta o HTML do relatório com os números tirados dos CSV e o imprime em PDF com o Chrome em modo headless.

## Menu

| Opção | O que faz | Origem |
|---|---|---|
| 1) Listar | mostra os registros (pede quantos; 0 = todos) | E2 |
| 2) Filtrar por categoria | mostra os registros de uma categoria, sem diferenciar maiúsculas | Anexo C |
| 3) Buscar por nome | sequencial ou binária, com o registro encontrado e o número de acessos | E7 |
| 4) Inserir | o novo registro recebe o próximo id livre e entra na fila de triagem | E3 |
| 5) Processar a triagem | aprova ou rejeita cada registro da fila, em ordem de chegada | E3 |
| 6) Remover | remove pelo id | E2 |
| 7) Alterar | altera os campos de um registro; Enter mantém o valor atual | Anexo C |
| 8) Desfazer | reverte a última inserção, remoção ou alteração (pilha) | E3 |
| 9) Ordenar | por nome, ano ou valor, com seleção, bolha, inserção, mergesort ou quicksort; mostra C(n), M(n) e tempo | E4 a E6 |
| 10) Executar experimento | roda as medições e grava os CSV | E8 |
| 0) Sair | libera toda a memória e mostra os contadores de nós vivos (todos 0) | E2 |

### Regras de integração

- **Estado "ordenado por nome":** fica no campo `ordenado_por_nome` da `struct Sistema` (`menu.c`) e aparece no cabeçalho do menu.
  - É calculado ao carregar o acervo e recalculado depois de toda operação que pode tirar o acervo de ordem: aprovar um registro da fila, alterar um nome, desfazer e ordenar.
  - A remoção não muda a ordem dos outros registros, então não mexe no estado.
  - O recálculo usa `acervo_esta_ordenado`, que não entra em C(n).
- **Busca binária:** só roda com o acervo ordenado por nome. Fora desse estado, o sistema avisa e oferece ordenar por nome com o mergesort. Antes de cada busca binária o índice (`acervo_indexa`) é montado de novo.
- **Entradas inválidas:** opção fora da faixa, texto no lugar de número ou campo vazio mostram uma mensagem e voltam ao menu. O fim da entrada (Ctrl+D) encerra liberando a memória.
- **Memória:** ao sair, o programa destrói o acervo, a pilha e a fila e imprime os contadores de nós vivos. Testamos uma sessão com todas as opções compilada com `-fsanitize=address,undefined`: não houve erros nem vazamentos.

## Organização

| Arquivo | Conteúdo |
|---|---|
| `acervo.h`, `acervo_lista.c`, `acervo_interno.h` | TAD acervo: lista duplamente encadeada e índice da busca binária. Novos no E8: `acervo_filtra_categoria` e `acervo_maior_id`. |
| `historico.h/.c`, `triagem.h/.c` | Pilha de histórico e fila de triagem (E3), sem alterações. |
| `ordenacao.h/.c` | Seleção, bolha, inserção, mergesort (E5) e quicksort com duas estratégias de pivô (E6), sem alterações. |
| `busca.h/.c` | Buscas sequencial e binária (E7), sem alterações. |
| `experimento.h/.c` | Opção 10: medições e gravação dos CSV. |
| `menu.h/.c` | Menu integrado e estado do sistema. |
| `main.c` | Abre o menu, ou roda só o experimento com `--experimento`. |
| `graficos.py` | Gera os gráficos a partir dos CSV. |
| `relatorio/` | Fonte do relatório (`gera_relatorio.py`, CSS e o diagrama `arquitetura.svg`). |

Os módulos `bateria.c` (E5) e `comparacao.c` (E6) não entram no E8: as medições deles foram substituídas pelo experimento desta etapa.

## Experimento

- **Entrada:** os n primeiros registros do `acervo.txt`, na ordem do arquivo, com n = 1.000, 2.000, 3.000, 4.000 e 5.000. O arquivo é lido de novo e o acervo do menu não muda.
- **Ordenação:** pelo campo `valor` (campo numérico 2), com os cinco métodos. O quicksort usa o pivô mediana de três (B do E6), que não degenera em entradas já ordenadas.
  - O enunciado pede o campo numérico usado do E4 ao E6, mas o E4 não foi aplicado e o E5 e o E6 mediram pelo nome.
  - Escolhemos `valor` porque o `ano` tem só 38 valores distintos, e com tantos empates a medição ficaria dominada pelas chaves iguais.
  - O campo e o pivô são `#define` em `experimento.h`.
- **Convenções** (as mesmas do E5 ao E7):
  - **C(n):** +1 por comparação entre chaves de dois registros.
  - **M(n):** +1 por cópia de um `Registro`; uma troca vale 3.
  - **Acessos:** +1 por `strcmp` com o nome de um registro.
  - **Tempo:** `clock()`, só durante a ordenação. Cada ordenação roda 5 vezes sobre a mesma entrada e fica o menor tempo; o programa confere que C(n) e M(n) se repetem nas 5 execuções.
- **Busca:** com os mesmos lotes do E7, restritos aos n registros: os n nomes (presentes) e os mesmos nomes com `#` no fim (ausentes). A sequencial roda na ordem do arquivo; a binária, depois do mergesort por nome.
- **Arquivos gravados:**
  - `ordenacao.csv`: `metodo;n;comparacoes;movimentacoes;tempo_ms`
  - `busca.csv`: `metodo;n;acessos_presentes;acessos_ausentes`
  - `equilibrio.csv` (extra, usado no relatório): `n;comparacoes_ordenar_nome;acessos_sequencial;acessos_binaria;k_estrela;compensa_a_partir_de`
- **Conferência:** o programa confere que todas as saídas estão ordenadas, que a busca acha todos os presentes e nenhum ausente, e que a memória foi liberada.
- **Comparação com o E7:** com n = 5.000, os acessos (2.269,48 e 11,07) e o k* = 24,50 são os mesmos do E7.

## Gráficos

O `graficos.py` lê os CSV e grava em `figuras/`:

- **G1:** C(n) em função de n, com escala log.
- **G2:** tempo em função de n.
- **G3:** acessos médios com nomes presentes, junto com as curvas (n + 1)/2 e log₂ n.
- **G4:** C(n)/n² para os métodos simples e C(n)/(n log₂ n) para o mergesort e o quicksort.
- **G5 (extra):** k* em função de n.

O script também imprime as tabelas usadas no relatório.

## Divisão de tarefas

> **[PREENCHER]** Quem fez o quê no E8: menu e integração, experimento e CSV, `graficos.py`, relatório, testes e apresentação.

## Uso de ferramentas de IA generativa

> **[REVISAR ANTES DE ENTREGAR]** O Anexo C pede que a declaração indique o que foi gerado pela IA e o que foi escrito pelo grupo.
>
> Rascunho fiel ao que aconteceu: o Claude (Anthropic) gerou o código novo do E8 (`menu.c`, `experimento.c/.h`, `main.c`, as funções novas de `acervo_lista.c`, o `Makefile`), o `graficos.py`, o gerador do relatório e o texto inicial deste README e do relatório, a pedido do grupo. Os módulos reaproveitados (acervo, pilha, fila, ordenação e busca) são os dos entregáveis E2 a E7. O grupo deve descrever aqui o que revisou, alterou e escreveu.
