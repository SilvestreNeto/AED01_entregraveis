 Grupo: 
 João Pedro Candido Calassa        matrícula:202303344
 Silvestre Ramos Carvalho Neto     matrícula:202600934
 Luiz Henrique Couto Carneiro      matrícula:202603055

(a) Fonte dos dados
 Dataset: Video Game Sales (vgsales.csv)
 Repositório: Zenodo, record 5898311
 Endereço: https://zenodo.org/records/5898311/files/vgsales.csv?download=1
 Total de registros na fonte original: 16.598 jogos catalogados (cada linha é um jogo lançado em uma plataforma específica, com identidade própria — título, ano, gênero e vendas).

(b) Correspondência de colunas
| Campo do acervo | Coluna original     | Observação |
|-----------------|---------------------|-------------------------------------------------------------|
|  id             | —                   | Gerado sequencialmente (1 a 5000) após a amostragem         |
|  nome           | Name                | Título do jogo; usado como chave de busca textual           |
|  ano            | Year                | Ano de lançamento (inteiro); critério de ordenação numérico |
|  valor          | Global_Sales        | Vendas globais em milhões de cópias (float); segundo critério de ordenação numérico |
|  categoria      | Genre               | Gênero do jogo (12 categorias: Action, Sports, Misc, Role-Playing, Shooter, Adventure, Racing, Platform, Simulation, Fighting, Strategy, Puzzle); usado para agrupamento/filtro |

Colunas descartadas: Rank, Platform, Publisher, NA_Sales, EU_Sales, JP_Sales, Other_Sales


(c) Critério de seleção dos 5.000 registros:

O CSV original vem ordenado de forma decrescente por "Global_Sales", então pegar os 5.000 primeiros produziria um acervo já ordenado pelo próprio campo "valor".

Foi aplicada "amostragem estratificada proporcional por categoria" , com semente fixa (seed=42):

1. Os registros válidos (16.327, após limpeza) são agrupados por gênero.
2. De cada grupo é sorteada uma quantidade proporcional ao tamanho do grupo no total, para preservar a distribuição original de gêneros dentro dos 5.000 registros.
3. A ordem final é embaralhada (shuffle com a mesma semente), eliminando qualquer resquício de ordenação por vendas ou por gênero.
4. Os ids são atribuídos sequencialmente (1 a 5000) sobre essa ordem já embaralhada.

Fizemos essa scolha para garantir que tenha representantes de todas as 12 categorias, sem ser excluída ou muito representada  e evita qualquer ordenação prévia.

(d) Decisões de limpeza
- Registros sem ano de lançamento (Year vazio ou N/A): removidos.
- Campos textuais (nome, categoria): qualquer ";" foi substituído por "," e aspas "" foram removidas, para não quebrar o formato de separação por ponto e vírgula; quebras de linha internas foram substituídas por espaço.
- Campos numéricos (ano, valor): convertidos e validados como inteiro/float; nenhum registro com valor não numérico foi mantido.
- Vendas globais ausentes: não houve casos na base original (0 registros com "Global_Sales" vazio).


(e) Divisão de tarefas: 
João Pedro ...; Escolha, download e exploração inicial do dataset e redação do README.

Silvestre Neto: Escrita do script "preparar.py" (limpeza e amostragem)

Luiz Henrique: Verificação do "acervo.txt" gerado: formato dos cinco campos, contagem dos 5.000 registros e conferência do resultado com os critérios de seleção e de limpeza (presença das 12 categorias e ausência de ordenação prévia).



Uso de IA: 
Foi utilizada IA (Claude, via Claude Code) como apoio ao desenvolvimento, contribuições:
Explicação da lógica para o script "preparar.py" (limpeza de campos, filtragem de registros inválidos, amostragem estratificada por gênero, autoteste de sanidade no final da execução).
