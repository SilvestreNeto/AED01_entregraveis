# E5 — Mergesort sobre o acervo

## Integrantes

- João Pedro Cândido Calassa (202303344)
- Silvestre Ramos Carvalho Neto (202600934)
- Luiz Henrique Couto Carneiro (202603055)

## Como compilar e rodar

```
make            # compila com -Wall -Wextra -std=c11 -O0
./acervo        # menu; a opção 10 roda a bateria completa
make bateria    # o mesmo que ./acervo --bateria (critério nome)
```

`./acervo --bateria <c>` aceita o critério como número: 0 = id, 1 = nome, 2 = ano, 3 = valor. A opção 9 do menu ordena o próprio acervo carregado, com qualquer método e critério, e confere a ordem no final.

## Organização

| Arquivo | Conteúdo |
|---|---|
| `acervo.h`, `acervo_lista.c`, `acervo_interno.h` | TAD acervo (lista encadeada). |
| `historico.h/.c`, `triagem.h/.c` | Pilha de histórico e fila de triagem do E3, sem alterações. |
| `ordenacao.h/.c` | Seleção, bolha, inserção e merge, a função de comparação única `ordena_compara` e o desafio `acervo_ordena_merge_lista`. |
| `bateria.h/.c` | Gera as tabelas abaixo. |
| `main.c` | Menu (opções 9 e 10 novas). |

Mudanças no acervo em relação ao E3:

- **Lista duplamente encadeada:** o nó ganhou o ponteiro `ant` para a inserção andar para trás deslocando registros, como no vetor, sem memória extra. `acervo_insere` e `acervo_remove_id` passaram a manter esse ponteiro.
- **Estrutura interna em `acervo_interno.h`:** as structs `No` e `acervo` saíram do `.c` e foram para esse header, incluído só por `acervo_lista.c` e `ordenacao.c`. O resto do programa continua vendo o tipo opaco.
- **`acervo_exporta`:** nova função que copia os registros para um vetor. É usada só pela bateria, para montar os recortes.

Critérios (`Criterio`): `CRIT_ID`, `CRIT_NOME`, `CRIT_ANO` e `CRIT_VALOR`. Todos os métodos chamam a mesma `ordena_compara`.

## Instrumentação

- **C(n):** +1 a cada comparação entre as chaves de dois registros (função `compara`, a única que incrementa o contador).
- **M(n):** +1 a cada cópia de um `Registro` inteiro (132 bytes), seguindo esta convenção em todos os métodos:
  - uma troca vale 3 (`tmp = x; x = y; y = tmp`), e a seleção só troca quando o menor não já está na posição;
  - na inserção, retirar a chave vale 1, cada deslocamento vale 1 e recolocar a chave vale 1;
  - no merge, cada cópia para o vetor auxiliar vale 1 e cada cópia de volta para o acervo vale 1.
- **O que não conta:** andar pela lista (`p = p->prox`) não entra nem em C(n) nem em M(n).
- **Tempo:** medido com `clock()`, só durante a ordenação, com o programa compilado em `-O0`.

### Como o merge ordena a lista

- `merge_rec(ini, n, ...)` ordena os `n` nós a partir de `ini`.
- **Caso base:** `n < 2`. As chamadas recursivas recebem `n/2` e `n - n/2`, ambos menores que `n` quando `n >= 2`, então a recursão sempre termina. A profundidade é ⌈log₂ 5000⌉ = 13.
- **Intercalação:** os registros do trecho são copiados para `aux` e intercalados de volta nos mesmos nós, sem religar a lista. Em empate a intercalação pega o da esquerda, então o merge é estável.
- **Vetor auxiliar:** tem `n` registros, é alocado **uma única vez** em `acervo_ordena_merge` e liberado no final.

### Recortes

O `acervo.txt` está em ordem crescente de id. Por isso a bateria embaralha os 5.000 registros com Fisher-Yates, usando um gerador próprio (xorshift32) com semente fixa 2026, e só depois corta: o recorte de `n` é formado pelos `n` primeiros registros da base embaralhada. Com isso os números saem iguais em qualquer máquina, a menos do tempo.

## 1. Tabela da curva de crescimento

Saída de `./acervo --bateria 1` (critério **nome**, entrada aleatória). Os fatores são a razão em relação à linha de n/2.

| n | método | C(n) | C(n)/C(n/2) | M(n) | M(n)/M(n/2) | tempo (ms) |
|---:|---|---:|---:|---:|---:|---:|
| 625 | inserção | 97848 | - | 98479 | - | 7.870 |
| 1250 | inserção | 399308 | 4.08x | 400565 | 4.07x | 36.796 |
| 2500 | inserção | 1562807 | 3.91x | 1565314 | 3.91x | 119.877 |
| 5000 | inserção | 6233540 | 3.99x | 6238547 | 3.99x | 512.015 |
| 625 | seleção | 195000 | - | 1863 | - | 11.043 |
| 1250 | seleção | 780625 | 4.00x | 3729 | 2.00x | 38.895 |
| 2500 | seleção | 3123750 | 4.00x | 7467 | 2.00x | 144.391 |
| 5000 | seleção | 12497500 | 4.00x | 14970 | 2.00x | 637.412 |
| 625 | merge | 5019 | - | 11702 | - | 1.136 |
| 1250 | merge | 11297 | 2.25x | 25904 | 2.21x | 2.259 |
| 2500 | merge | 25077 | 2.22x | 56808 | 2.19x | 4.906 |
| 5000 | merge | 55134 | 2.20x | 123616 | 2.18x | 10.760 |

### Cenários de entrada (n = 5.000, critério nome)

| método | entrada | C(n) | M(n) | tempo (ms) |
|---|---|---:|---:|---:|
| inserção | aleatória | 6233540 | 6238547 | 509.601 |
| inserção | já ordenada | 4999 | 9998 | 0.569 |
| inserção | inversa | 12497329 | 12506664 | 934.118 |
| seleção | aleatória | 12497500 | 14970 | 633.980 |
| seleção | já ordenada | 12497500 | 0 | 666.001 |
| seleção | inversa | 12497500 | 8271 | 661.904 |
| bolha | aleatória | 12485097 | 18685647 | 1411.520 |
| bolha | já ordenada | 4999 | 0 | 0.440 |
| bolha | inversa | 12497500 | 37489998 | 1770.486 |
| merge | aleatória | 55134 | 123616 | 9.122 |
| merge | já ordenada | 29804 | 123616 | 6.416 |
| merge | inversa | 32249 | 123616 | 6.683 |

Os tempos variam alguns milissegundos entre execuções. As contagens C(n) e M(n) são sempre as mesmas.

## 2. Conta de memória

`sizeof(Registro)` = 132 bytes.

**(a) e (b)** Vetor auxiliar do merge e bytes de dados movidos, calculados como M(n) × 132:

| n | vetor auxiliar do merge | bytes movidos: inserção | seleção | merge |
|---:|---:|---:|---:|---:|
| 625 | 82.500 | 12.999.228 | 245.916 | 1.544.664 |
| 1.250 | 165.000 | 52.874.580 | 492.228 | 3.419.328 |
| 2.500 | 330.000 | 206.621.448 | 985.644 | 7.498.656 |
| 5.000 | 660.000 | 823.488.204 | 1.976.040 | 16.317.312 |

Inserção e seleção usam 0 byte de memória adicional.

**(c) Conclusão: a memória se pagou.**

- **Contra a inserção:** com n = 5.000, o merge gastou 660.000 bytes a mais para mover 16,3 MB em vez de 823,5 MB, ou seja, 50 vezes menos dados. O tempo caiu de 512 ms para 10,8 ms (47 vezes).
- **Contra a seleção:** a seleção move menos dados que o merge (2,0 MB contra 16,3 MB), mas faz 12.497.500 comparações contra 55.134 (227 vezes mais) e levou 637 ms contra 10,8 ms.
- **Em todos os tamanhos:** o vetor auxiliar custa 132 bytes por registro e, em todos os n medidos, o merge terminou entre 7 vezes (n = 625) e 48 vezes (n = 5.000) mais rápido que o método simples mais rápido.

## 3. Leitura dos números

**(a) Fator ao dobrar n.**

- **Seleção:** o C(n) se multiplica por exatamente **4,00** a cada dobra (195.000 → 780.625 → 3.123.750 → 12.497.500), porque faz n(n−1)/2 comparações e (2n)² / n² = 4.
- **Mergesort:** o fator fica entre **2,20 e 2,25**, um pouco acima de 2, porque 2n·log(2n) / (n·log n) = 2·(1 + 1/log₂ n): com n = 2.500, a conta dá 2·(1 + 1/11,3) ≈ 2,18.
- **O que isso significa:** essa diferença entre 4 e 2,2 é a diferença entre n² e n log n. Ela se acumula a cada dobra: de 625 para 5.000, o C(n) da seleção cresceu 64 vezes e o do merge, 11.
- **Inserção:** também dobra perto de 4 (3,91 a 4,08), porque em entrada aleatória ela faz cerca de n²/4 comparações.

**(b) O M(n) do merge não muda com a entrada.** Ele dá 123.616 nos três cenários. A cada nível da recursão, todo registro é copiado para o vetor auxiliar e de volta, sem depender de nenhuma comparação, e são ⌈log₂ n⌉ níveis: cerca de 2 · 5.000 · 12,4. O que muda é o C(n), que cai de 55.134 para 29.804 na entrada ordenada, porque uma metade se esgota cedo e o resto é copiado sem comparar.

**(c) Método simples batendo o merge.**

- **Entrada aleatória:** em nenhum tamanho medido um método simples bate o merge. Com n = 625, a inserção levou 7,9 ms e o merge 1,1 ms.
- **Entrada já ordenada:** a inserção e a bolha batem o merge. Com n = 5.000, a inserção faz 4.999 comparações e 9.998 movimentações (0,57 ms), contra 29.804 comparações e 123.616 movimentações do merge (6,4 ms). A inserção só compara cada registro com o anterior e para, enquanto o merge copia tudo em todos os níveis de qualquer jeito.
- **Em M(n):** a seleção move menos que o merge em todos os tamanhos (14.970 contra 123.616 com n = 5.000), porque faz no máximo uma troca por posição. O que ela perde está nas comparações.

## 4. Desafio: mergesort na lista encadeada

Em `acervo_ordena_merge_lista`, cada trecho é cortado ao meio, andando até a metade, e as duas metades ordenadas são intercaladas religando os ponteiros `prox`. Nenhum registro é copiado e não há vetor auxiliar. No final, uma passada refaz `ant` e `fim`.

| n | C(n) vetor | C(n) lista | M(n) vetor | M(n) lista | ponteiros religados (lista) | memória aux vetor | memória aux lista | tempo vetor (ms) | tempo lista (ms) |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 625 | 5019 | 5019 | 11702 | 0 | 6267 | 82500 | 0 | 1.136 | 0.605 |
| 1250 | 11297 | 11297 | 25904 | 0 | 13795 | 165000 | 0 | 2.259 | 1.108 |
| 2500 | 25077 | 25077 | 56808 | 0 | 30075 | 330000 | 0 | 4.906 | 2.527 |
| 5000 | 55134 | 55134 | 123616 | 0 | 65132 | 660000 | 0 | 10.760 | 8.769 |

O que mudou:

- **Comparações:** o C(n) é idêntico, porque as duas versões dividem no mesmo ponto e desempatam do mesmo jeito.
- **Movimentações:** o M(n) cai de 123.616 cópias de 132 bytes para zero. No lugar delas entram 65.132 escritas de ponteiro de 8 bytes, cerca de 0,5 MB, contra 16,3 MB de registros copiados.
- **Memória:** os 660.000 bytes do vetor auxiliar deixam de existir.
- **Tempo:** a versão da lista foi mais rápida em todos os tamanhos, mesmo tendo que andar até o meio de cada trecho para cortá-lo. Esse é o motivo de `std::list::sort` ser um mergesort.

## 5. Divisão de tarefas

**João Pedro Cândido Calassa:**
- Mergesort com vetor auxiliar (`merge_rec` e `acervo_ordena_merge`).
- Lista duplamente encadeada no acervo (ponteiro `ant`) e `acervo_interno.h`.
- Instrumentação de C(n) e M(n) e a convenção de contagem.
- Desafio opcional: mergesort na lista encadeada (`acervo_ordena_merge_lista`).
- Resposta da pergunta (a).
- `README.md`.

**Silvestre Ramos Carvalho Neto:**
- Métodos simples em `ordenacao.c`: seleção, bolha e inserção.
- Função de comparação única (`ordena_compara`) e o tipo `Criterio`.
- Módulo da bateria (`bateria.c`): embaralhamento, recortes e cenários de entrada, com a função `acervo_exporta`.
- Conta de memória e resposta da pergunta (b).

**Luiz Henrique Couto Carneiro:**
- Opções 9 e 10 do menu em `main.c` e o modo `--bateria`.
- Impressão das tabelas da bateria e conferência da ordem ao final de cada ordenação (`acervo_esta_ordenado`).
- `Makefile`.
- Execução dos testes e verificação de memória.
- Resposta da pergunta (c).

## 6. Uso de ferramentas de IA generativa

Utilizamos o Claude, da Anthropic, como apoio durante o desenvolvimento do trabalho.

A IA foi utilizada como recurso complementar de aprendizagem, auxiliando na compreensão das decisões tomadas durante o desenvolvimento.