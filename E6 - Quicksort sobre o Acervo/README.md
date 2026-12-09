# E6 — Quicksort sobre o acervo

## Integrantes

- João Pedro Cândido Calassa (202303344)
- Silvestre Ramos Carvalho Neto (202600934)
- Luiz Henrique Couto Carneiro (202603055)

## Como compilar e rodar

```
make            # compila com -Wall -Wextra -std=c11 -O0
./acervo        # menu
make compara    # o mesmo que ./acervo --compara (opção 11, critério nome)
make valida     # o mesmo que ./acervo --valida (opção 12)
make zip        # gera o E6.zip
```

No menu, a opção 9 ganhou os métodos 5 (quicksort com pivô no primeiro elemento) e 6 (quicksort com mediana de três). As opções 11 (tabela comparativa) e 12 (testes do quicksort) são novas. `./acervo --compara <c>` aceita outro critério: 0 = id, 1 = nome, 2 = ano, 3 = valor.

O código novo está em `ordenacao.c` (o quicksort) e em `comparacao.c` (opções 11 e 12). Em `bateria.c`, só tornamos públicas duas funções do E5 para reaproveitar a mesma ordem embaralhada. O resto é igual ao E5.

## Como implementamos

- O acervo é uma lista duplamente encadeada, então não dá para acessar por índice. Fizemos a partição do Ziviani (Aula 13) com dois "cursores", `i` e `j`, que guardam o nó e a posição dele na lista. O `i` anda pelo `prox` e o `j` pelo `ant`. As posições servem para os testes `i <= j`, `esq < j` e `i < dir`.
- Como no E5, as trocas mudam só os registros dentro dos nós, e os ponteiros da lista ficam iguais. O quicksort não aloca nada no heap.
- **Pivô A:** o primeiro registro do trecho.
- **Pivô B:** a mediana entre o primeiro, o do meio e o último registro do trecho.
- Nos dois casos, o pivô é copiado para `x` e não muda de lugar antes da partição. A recursão é a da aula, com as duas chamadas.

## Contagens

Seguimos a mesma convenção do E5:

- **C(n):** +1 a cada comparação entre dois registros, inclusive as da mediana de três. Todas passam pela `ordena_compara`.
- **M(n):** +1 a cada cópia de um `Registro`. Copiar o pivô vale 1, e cada troca vale 3, mesmo quando `i == j`.
- **Tempo:** `clock()`, medido só durante a ordenação, com o programa compilado em `-O0`.
- **Profundidade:** guardamos também a profundidade máxima da recursão (`profundidade_max`).

A entrada é a mesma da medição de n = 5.000 do E5: o `acervo.txt` embaralhado com a semente 2026, pelo critério nome. Por isso, a linha do mergesort dá o mesmo C(n) e M(n) do E5 (55.134 e 123.616). Cada método ordena uma cópia nova dessa ordem. No final, o programa confere se a saída está ordenada e tem os mesmos registros da entrada.

## Tabela comparativa

Saída de `./acervo --compara`:

| Metodo                             |      C(n) |      M(n) | Tempo (ms) |
|------------------------------------|----------:|----------:|-----------:|
| Mergesort (E5)                     |     55134 |    123616 |      1.704 |
| Quicksort - pivo primeiro elemento |     90334 |     53241 |      1.475 |
| Quicksort - pivo mediana de tres   |     82142 |     53407 |      1.533 |

```text
Entrada: acervo.txt embaralhado como na medicao de n = 5000 do E5 (semente 2026)
Ordem inicial: pares em ordem: 2516/4999 (50.33%) | runs: 2484 | empatados: 1191
Referencias: n*log2 n = 61438.6 | 1.386*n*log2 n = 85153.8 | MS 0.897 (C/n*log2 n) | QS-A 1.061 | QS-B 0.965 (C/1.386*n*log2 n)
Profundidade maxima da recursao: QS-A 28 | QS-B 22
Memoria auxiliar: mergesort 660000 B (n x 132 B) | quicksort 0 B (so a pilha)
Estabilidade: 663 pares vizinhos empatados na saida | invertidos: MS 0 | QS-A 316 | QS-B 354
Verificacao: as 3 saidas estao ordenadas e com os mesmos registros - OK
```

O tempo muda um pouco a cada execução, mas C(n) e M(n) não mudam. Rodamos o programa 10 vezes, e as medianas foram 1,832 ms (mergesort), 1,511 ms (QS-A) e 1,555 ms (QS-B). Os dois quicksorts foram mais rápidos que o mergesort nas 10 execuções.

O tempo do mergesort no README do E5 (10,760 ms) foi medido em outro computador. Neste, a bateria do E5 mede cerca de 1,6 ms para o mesmo caso.

Computador usado: Intel Core i5-1235U, Ubuntu 26.04, gcc 15.2.0.

## Respostas

**(a)** O mergesort fez menos comparações: 55.134, contra 82.142 do QS-B e 90.334 do QS-A. Nas movimentações foi o contrário: os quicksorts fizeram cerca de 53 mil, umas 2,3 vezes menos que as 123.616 do mergesort. Isso acontece porque o mergesort copia todos os registros para o vetor auxiliar e de volta em cada nível, enquanto o quicksort só move os registros que trocam de lado.

Em relação às fórmulas, o mergesort fez 0,897 · n log2 n. Os quicksorts ficaram perto de 1,386 n log2 n: 0,965 vez esse valor no B e 1,061 no A. O A passou um pouco do valor teórico porque, na partição do Ziviani, o pivô continua dentro de uma das partes e volta a ser comparado nas partições seguintes.

**(b)** Fez diferença, mas pequena. O QS-B fez 9% menos comparações e teve uma recursão menos funda (22 contra 28 níveis), e M(n) ficou quase igual. Como a entrada está embaralhada (só 50,3% dos pares vizinhos estão em ordem), o primeiro elemento já funciona como um pivô aleatório.

A diferença aparece mesmo quando a entrada já está ordenada. Com o acervo em ordem de id, ordenando por id, o QS-A fez 12.507.498 comparações e chegou a 4.999 níveis. O QS-B fez 61.820 comparações com 12 níveis.

**(c)** Escolheríamos o mergesort:

- O quicksort foi só um pouco mais rápido (uns 0,3 ms) e não usa memória extra, enquanto o mergesort aloca 660.000 B.
- O mergesort é estável. Ele não inverteu nenhum dos 663 pares empatados por nome, e os quicksorts inverteram 316 (A) e 354 (B). Isso faz diferença quando alguém ordena por um critério e depois por outro na opção 9.
- O acervo é carregado em ordem de id, que é justamente o pior caso do QS-A.

Se a memória fosse um problema, usaríamos o QS-B.

## Recursão e pilha

Na tabela, a recursão chegou a 28 níveis no QS-A e a 22 no QS-B. O mergesort tem 13 níveis.

Para ver o pior caso, a opção 12 ordena entradas que já estão em ordem pelo próprio critério:

| Criterio | Metodo | C(n) | M(n) | Profundidade | Tempo (ms) |
|---|---|---:|---:|---:|---:|
| id | Quicksort - pivo primeiro elemento | 12507498 | 19996 | 4999 | 72.782 |
| id | Quicksort - pivo mediana de tres | 61820 | 11808 | 12 | 0.504 |
| nome | Quicksort - pivo primeiro elemento | 12214183 | 19967 | 4884 | 91.440 |
| nome | Quicksort - pivo mediana de tres | 62918 | 13343 | 13 | 0.789 |
| ano | Quicksort - pivo primeiro elemento | 750534 | 58559 | 231 | 4.655 |
| ano | Quicksort - pivo mediana de tres | 66073 | 58559 | 19 | 0.695 |
| valor | Quicksort - pivo primeiro elemento | 1117147 | 43901 | 993 | 5.504 |
| valor | Quicksort - pivo mediana de tres | 65527 | 43585 | 19 | 0.598 |

Por id e por nome, o QS-A quase não divide nada e chega perto de n níveis. Por ano e por valor a profundidade é menor, porque há muitas chaves repetidas e as varreduras param nelas, dividindo esses grupos ao meio. O QS-B ficou entre 12 e 19 níveis em todos os casos.

**Teste da pilha:** segundo o gcc (`-fstack-usage`), cada chamada de `quick_rec` usa até 144 B. Testamos o `./acervo --valida` com `ulimit -s`:

- com 8 MB (padrão do Linux) e 1 MB (padrão do Windows), terminou normalmente;
- com 640 KB, ainda terminou;
- com 632 KB ou menos, deu falha de segmentação (código 139) no QS-A por id, sem mensagem nenhuma. É o estouro da pilha com os 4.999 níveis.

Como com 1 MB não estourou, deixamos a recursão como na aula, sem fazer a recursão só na parte menor.

Cuidado: no menu, o acervo é carregado em ordem de id. Por isso, usar a opção 9 com o método 5 pelo critério id logo no início cai exatamente nesse pior caso.

## Testes

- A opção 12 ordena pelos 4 critérios com os 3 métodos e roda os 8 casos de pior caso acima. As 20 saídas estão ordenadas e têm os mesmos registros da entrada.
- O `valgrind --leak-check=full` nas opções 11 e 12 não mostrou erros nem vazamentos.
- O programa compila sem avisos com `-Wall -Wextra -std=c11`.
- A bateria do E5 (opção 10) continua dando os mesmos C(n) e M(n) do E5 nos 4 critérios.

## Divisão de tarefas

| Integrante | O que fez |
|---|---|
| João Pedro Cândido Calassa | Partição com cursores na lista (`particao`, `avanca`, `recua`), recursão (`quick_rec`) e contagem de C(n), M(n) e profundidade. Resposta (a). |
| Silvestre Ramos Carvalho Neto | Mediana de três, diagnóstico da ordem (`acervo_diagnostica`), opção 12 e teste da pilha. Resposta (b) e seção de recursão. |
| Luiz Henrique Couto Carneiro | Opção 11 (tabela, conferências e estabilidade), Makefile e .zip. Resposta (c) e montagem do README. |

Todos revisaram o código uns dos outros.

## Uso de IA

Utilizamos o Claude, da Anthropic, como apoio durante o desenvolvimento do trabalho.

A IA foi utilizada como recurso complementar de aprendizagem, auxiliando na compreensão das decisões tomadas durante o desenvolvimento do "E6: Quicksort sobre o Acervo".
