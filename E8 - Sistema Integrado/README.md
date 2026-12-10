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

```
## Divisão de tarefas

João Pedro Cândido Calassa ficou responsável pela integração das estruturas ao menu: as opções de inserir, processar a triagem, remover, alterar e desfazer, as funções novas do acervo (acervo_filtra_categoria e acervo_maior_id) e a regra do estado "ordenado por nome", que define quando ele é recalculado. No relatório, escreveu a seção de arquitetura e montou o diagrama dos módulos. Também redigiu o README.

Silvestre Ramos Carvalho Neto ficou responsável pela ordenação e pelo experimento: a opção de ordenar, o módulo experimento.c, com os recortes dos n primeiros registros, as repetições, a gravação dos CSV e o cálculo do ponto de equilíbrio, e o script graficos.py. No relatório, escreveu as seções de ordenação e de busca, com o confronto entre teoria e medida.

Luiz Henrique Couto Carneiro ficou responsável pela estrutura do menu e pela entrega: as opções de listar, filtrar por categoria e buscar por nome, o tratamento de entradas inválidas, a liberação da memória ao sair, o Makefile, os testes de memória e o arquivo .zip. No relatório, escreveu as seções do acervo e das conclusões.

## Uso de ferramentas de IA generativa

Usamos o Claude Code como apoio no desenvolvimento.
A IA foi utilizada como recurso complementar de aprendizagem, auxiliando na compreensão das decisões tomadas durante o desenvolvimento do entregável, principalmente na implementação das funções de geração de CSV.