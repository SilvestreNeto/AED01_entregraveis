# E7 — Busca no acervo

## Integrantes

- João Pedro Cândido Calassa (202303344)
- Silvestre Ramos Carvalho Neto (202600934)
- Luiz Henrique Couto Carneiro (202603055)

## Como compilar e rodar

```
make            # compila
./acervo        # roda o experimento do E7
make menu       # abre o menu do E6
```

Sem o `make`, é preciso colocar o `-lm` no final, por causa do `log2` e do `ceil`:

```
gcc -Wall -Wextra -std=c11 -O0 *.c -o acervo -lm
```

## O que fizemos

Partimos do código do E6. As buscas estão em `busca.c` e o experimento, no `main.c`.

- **Contagem:** cada `strcmp` com o nome de um registro vale 1 acesso.
- **Índice:** o acervo é uma lista encadeada, então guardamos o endereço de cada nó em um vetor para a binária ir direto ao meio. Isso muda o tempo, mas não o número de acessos.
- **Ordenação:** escolhemos o mergesort do E5, que fez menos comparações que o quicksort do E6 (55.322 contra 82.946 com mediana de três).

## Resultado

Execução mais rápida de 11, em um Intel Core i5-1235U com Ubuntu 26.04 e gcc 15.2.0:

```text
=== E7 - Busca por nome no acervo | n = 5000 registros ===

|                                  | Acessos medios          | Tempo (ms)                           |
| Busca                            |  presentes |   ausentes |  presentes |   ausentes | dois lotes |
|----------------------------------|-----------:|-----------:|-----------:|-----------:|-----------:|
| Sequencial (ordem do acervo.txt) |    2269.48 |    5000.00 |     64.111 |    138.015 |    202.126 |
| Binaria (ordenado por nome)      |      11.07 |      12.36 |      1.593 |      1.770 |      3.363 |

Mergesort por nome: C(n) = 55322 | M(n) = 123616 | tempo = 2.947 ms
k* = 55322 / (2269.48 - 11.07) = 24.50
ordenar compensa a partir de 25 buscas

Teoria: (n + 1)/2 = 2500.50 | n = 5000 | log2 n = 12.29
Registros com nome repetido: 1191 | nomes distintos: 4337
Exemplo: "Need for Speed: Most Wanted" | sequencial: id 6 | binaria: id 1925
Registros diferentes em 563 das 5000 buscas com nomes presentes
nos vivos: 0
```

## Respostas

**1.** Quase todas. A sequencial com ausentes fez 5.000 acessos (n), e a binária ficou perto de log2 n = 12,29: 11,07 com presentes e 12,36 com ausentes. Só a sequencial com presentes ficou abaixo: 2.269,48, contra 2.500,50 da teoria. A causa são os nomes repetidos (1.191 registros), porque a busca sempre para na primeira ocorrência.

**2.** k* = 24,50, então ordenar compensa a partir de 25 buscas. Isso vale se ordenarmos uma vez só. Uma inserção no fim da lista pode desfazer a ordem, e ordenar de novo custou 29.821 comparações, ou seja, mais 14 buscas para compensar. Já a remoção mantém a ordem, só exige refazer o índice. Com muitas inserções e poucas buscas entre elas, a sequencial é melhor.

**3.** Nem sempre é o mesmo. A sequencial devolve o primeiro do arquivo, e a binária, o primeiro repetido em que o `meio` cair. Elas deram registros diferentes em 563 das 5.000 buscas. Por exemplo, para "Need for Speed: Most Wanted", a sequencial devolveu o id 6 e a binária, o 1925.

## Divisão de tarefas

- **João Pedro:** as duas buscas, a contagem de acessos, o README e a resposta 1.
- **Silvestre:** a ordenação por nome, o índice, o k* e a resposta 2.
- **Luiz Henrique:** o experimento (`main.c`), o `menu.c`, o `Makefile`, os testes e a resposta 3.

## Uso de IA

Utilizamos o Claude, da Anthropic, como apoio durante o desenvolvimento do trabalho.

A IA foi utilizada como recurso complementar de aprendizagem, auxiliando na compreensão das decisões tomadas durante o desenvolvimento do "E7: Busca no Acervo".