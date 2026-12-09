#!/usr/bin/env python3
"""gera_relatorio.py -- E8 - Sistema integrado.

Monta o relatorio.html a partir dos CSV (as tabelas e os numeros citados no
texto saem dos arquivos, nao sao digitados) e o converte em ../relatorio.pdf
com o Chrome em modo headless.

    python3 relatorio/gera_relatorio.py
"""

import csv
import math
import os
import shutil
import subprocess

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.dirname(AQUI)


def le_csv(nome):
    with open(os.path.join(RAIZ, nome), newline="", encoding="utf-8") as f:
        linhas = list(csv.DictReader(f, delimiter=";"))
    for l in linhas:
        for k, v in l.items():
            if k != "metodo":
                l[k] = float(v) if "." in v else int(v)
    return linhas


def br(v, casas=0):
    s = f"{v:,.{casas}f}"
    return s.replace(",", "X").replace(".", ",").replace("X", ".")


ORD = le_csv("ordenacao.csv")
BUS = le_csv("busca.csv")
EQ = le_csv("equilibrio.csv")
NS = sorted({l["n"] for l in ORD})
N = NS[-1]
NOME = {"selecao": "Seleção", "bolha": "Bolha", "insercao": "Inserção", "mergesort": "Mergesort",
        "quicksort": "Quicksort (mediana de 3)"}
QUAD = {"selecao", "bolha", "insercao"}


def f(m, n):
    return n * n if m in QUAD else n * math.log2(n)


def o(m, n=N):
    return next(l for l in ORD if l["metodo"] == m and l["n"] == n)


def b(m, n=N):
    return next(l for l in BUS if l["metodo"] == m and l["n"] == n)


def razao(m, n=N):
    return o(m, n)["comparacoes"] / f(m, n)


# acervo
registros = [l.rstrip("\n").split(";") for l in open(os.path.join(RAIZ, "acervo.txt"), encoding="utf-8")]
anos = [int(r[2]) for r in registros]
vals = [float(r[3]) for r in registros]
cats = {}
for r in registros:
    cats[r[4]] = cats.get(r[4], 0) + 1
nomes_rep = len(registros) - len({r[1] for r in registros})

# tabelas
tab_ord = "".join(
    f"<tr><td>{NOME[m]}</td><td>{br(o(m)['comparacoes'])}</td><td>{br(o(m)['movimentacoes'])}</td>"
    f"<td>{br(o(m)['tempo_ms'], 3)}</td><td>{'n²' if m in QUAD else 'n log₂ n'}</td><td>{br(razao(m), 3)}</td></tr>"
    for m in NOME)
tab_razao = "".join(
    f"<tr><td>{NOME[m]}</td>" + "".join(f"<td>{br(razao(m, n), 3)}</td>" for n in NS) + "</tr>" for m in NOME)
tab_busca = "".join(
    f"<tr><td>{br(n)}</td><td>{br(b('sequencial', n)['acessos_presentes'], 2)}</td>"
    f"<td>{br((n + 1) / 2, 1)}</td><td>{br(b('sequencial', n)['acessos_ausentes'], 2)}</td>"
    f"<td>{br(b('binaria', n)['acessos_presentes'], 2)}</td><td>{br(b('binaria', n)['acessos_ausentes'], 2)}</td>"
    f"<td>{br(math.log2(n), 2)}</td></tr>" for n in NS)
tab_eq = "".join(
    f"<tr><td>{br(l['n'])}</td><td>{br(l['comparacoes_ordenar_nome'])}</td>"
    f"<td>{br(l['acessos_sequencial'] - l['acessos_binaria'], 2)}</td><td>{br(l['k_estrela'], 2)}</td>"
    f"<td>{l['compensa_a_partir_de']}</td></tr>" for l in EQ)
eq_n = EQ[-1]

tempo = {m: o(m)["tempo_ms"] for m in NOME}
mais_rapido_simples = min(("selecao", "bolha", "insercao"), key=lambda m: tempo[m])

html = f"""<!doctype html>
<html lang="pt-BR"><head><meta charset="utf-8"><title>E8 - Relatório de desempenho</title>
<link rel="stylesheet" href="estilo_relatorio.css"></head><body>

<section class="capa">
  <p class="disc">INF0286 · Algoritmos e Estruturas de Dados 1 · Turma A · 2026/2</p>
  <h1>Gerenciador de acervo de jogos</h1>
  <p class="subt">E8 · Sistema integrado e relatório de desempenho</p>
  <div class="autores">
    <p>João Pedro Cândido Calassa · 202303344</p>
    <p>Silvestre Ramos Carvalho Neto · 202600934</p>
    <p>Luiz Henrique Couto Carneiro · 202603055</p>
  </div>
  <p class="data">Goiânia, dezembro de 2026</p>
</section>

<h2>1. Acervo</h2>
<p>Cada registro é um <b>jogo eletrônico</b> lançado comercialmente em uma plataforma. A fonte é a base <b>Video Game Sales</b> (<code>vgsales.csv</code>, 16.598 jogos), publicada no Zenodo (registro 5898311: <code>zenodo.org/records/5898311</code>). No E1, o <code>preparar.py</code> removeu os jogos sem ano e sorteou 5.000 registros, com amostragem estratificada por gênero e semente fixa; depois embaralhou a ordem e numerou os ids.
O <code>acervo.txt</code> tem {br(len(registros))} registros com ids de 1 a {br(len(registros))}, um por linha, com campos separados por ponto e vírgula.</p>
<table class="compacta texto">
<tr><th>Campo</th><th>Uso no sistema</th><th>No acervo</th></tr>
<tr><td><code>id</code></td><td>identificador único</td><td>1 a {br(len(registros))}, em ordem crescente no arquivo</td></tr>
<tr><td><code>nome</code></td><td>chave textual das buscas</td><td>título do jogo; {br(len({r[1] for r in registros}))} nomes distintos ({br(nomes_rep)} repetições, versões para plataformas diferentes)</td></tr>
<tr><td><code>ano</code></td><td>campo numérico 1</td><td>ano de lançamento, de {min(anos)} a {max(anos)} ({len(set(anos))} valores distintos)</td></tr>
<tr><td><code>valor</code></td><td>campo numérico 2</td><td>vendas globais em milhões de unidades, de {br(min(vals), 2)} a {br(max(vals), 2)} ({len(set(vals))} valores distintos)</td></tr>
<tr><td><code>categoria</code></td><td>filtro do menu</td><td>gênero: {len(cats)} categorias, de {min(cats.values())} ({min(cats, key=cats.get)}) a {max(cats.values())} ({max(cats, key=cats.get)}) registros</td></tr>
</table>
<p>Como o arquivo está em ordem de id, que não tem relação com o nome nem com o valor, os primeiros <i>n</i> registros formam uma entrada aleatória para a ordenação por <code>valor</code> (o campo usado no experimento) e para as buscas por nome. O enunciado pede o campo numérico usado do E4 ao E6, mas o E4 não foi aplicado e o E5 e o E6 mediram pelo nome. Escolhemos o <code>valor</code> e não o <code>ano</code> porque o ano tem só {len(set(anos))} valores distintos: com tantos empates, a ordenação mediria sobretudo o tratamento de chaves iguais.</p>

<h2>2. Arquitetura</h2>
<p>O programa é dividido em módulos com interface em <code>.h</code>. O <code>menu.c</code> guarda uma <code>struct Sistema</code> com os três TADs e o estado <code>ordenado_por_nome</code>, que libera ou bloqueia a busca binária e é recalculado depois de inserir, aprovar, alterar um nome, desfazer ou ordenar.</p>
<figure class="diagrama">{open(os.path.join(AQUI, 'arquitetura.svg'), encoding='utf-8').read()}</figure>
<ul class="denso">
<li><b>Acervo:</b> lista duplamente encadeada (<code>No</code> com <code>prox</code> e <code>ant</code>), com <code>inicio</code>, <code>fim</code> e <code>tamanho</code>. Todas as ordenações trabalham sobre os próprios nós da lista: trocam os registros de lugar sem religar ponteiros.</li>
<li><b>Vetor auxiliar do mergesort:</b> <code>Registro aux[n]</code> ({br(132 * N)} bytes com n = {br(N)}), alocado uma vez por ordenação e liberado no fim. O quicksort não aloca nada; usa só a pilha de recursão.</li>
<li><b>Índice da busca binária:</b> vetor <code>No *indice[n]</code> com o endereço de cada nó, montado por <code>acervo_indexa</code>. Ele deixa a binária ir direto ao meio da lista e é descartado sempre que a lista muda.</li>
<li><b>Pilha e fila:</b> listas encadeadas próprias. A pilha guarda <code>Operacao</code> (tipo e cópia do registro anterior), e a fila guarda os <code>Registro</code> que esperam aprovação.</li>
<li><b>Experimento:</b> lê o <code>acervo.txt</code> de novo para um vetor <code>base[5000]</code> e monta acervos temporários com os <i>n</i> primeiros, sem tocar no acervo do menu.</li>
</ul>

<h2>3. Ordenação</h2>
<p>Cada método ordenou os <i>n</i> primeiros registros por <code>valor</code> ({len(NS)} tamanhos, de {br(NS[0])} a {br(N)}). O quicksort usa o pivô mediana de três (E6). As contagens seguem as convenções do E5 ao E7. O tempo é o menor de 5 execuções com <code>-O0</code>, e a ordem final foi conferida em todas.</p>
<div class="par">
<figure><img src="../figuras/G1_comparacoes.png"></figure>
<figure><img src="../figuras/G2_tempo.png"></figure>
</div>
<table>
<tr><th>Método (n = {br(N)})</th><th>C(n)</th><th>M(n)</th><th>tempo (ms)</th><th>f(n)</th><th>C(n)/f(n)</th></tr>
{tab_ord}
</table>
<figure><img class="largo" src="../figuras/G4_razao.png"></figure>
<table class="compacta">
<tr><th>C(n)/f(n)</th>{''.join(f'<th>n = {br(n)}</th>' for n in NS)}</tr>
{tab_razao}
</table>
<p><b>Teoria e medida.</b> Em todos os métodos a razão C(n)/f(n) fica praticamente constante quando <i>n</i> cresce, o que confirma a ordem de grandeza. As constantes também batem com a análise:</p>
<ul class="denso">
<li><b>Seleção:</b> faz sempre n(n − 1)/2 comparações, então a razão é (n − 1)/(2n), que tende a 0,5: deu {br(razao('selecao'), 4)} com n = {br(N)}.</li>
<li><b>Bolha:</b> no pior caso também faz n(n − 1)/2. A parada antecipada (quando uma passada não troca nada) quase não ajuda em entrada aleatória: a razão ficou em {br(razao('bolha'), 3)}. Ela é o método mais lento ({br(tempo['bolha'])} ms) porque também troca muito: M(n) = {br(o('bolha')['movimentacoes'])}, perto de 3 · n²/4.</li>
<li><b>Inserção:</b> em média cada registro anda metade do trecho já ordenado, ou seja, cerca de n²/4 comparações. A razão ficou em {br(razao('insercao'), 3)}, perto de 0,25.</li>
<li><b>Mergesort:</b> a teoria dá C(n) ≈ n log₂ n − 1,25 n no caso médio, então a razão é 1 − 1,25/log₂ n. Isso dá {br(1 - 1.25 / math.log2(NS[0]), 3)} com n = {br(NS[0])} e {br(1 - 1.25 / math.log2(N), 3)} com n = {br(N)}; medimos {br(razao('mergesort', NS[0]), 3)} e {br(razao('mergesort'), 3)}. Por isso a razão sobe devagar em direção a 1.</li>
<li><b>Quicksort:</b> com o pivô no primeiro elemento a constante esperada é 2 ln 2 ≈ 1,386. Com a mediana de três ela cai para (12/7) ln 2 ≈ 1,188. A medida oscila entre {br(min(razao('quicksort', n) for n in NS), 3)} e {br(max(razao('quicksort', n) for n in NS), 3)}, porque a escolha do pivô depende dos dados de cada recorte.</li>
</ul>
<p>No <b>tempo</b>, as curvas acompanham C(n) e M(n). Com n = {br(N)}, o mergesort levou {br(tempo['mergesort'], 1)} ms e o quicksort {br(tempo['quicksort'], 1)} ms, contra {br(tempo[mais_rapido_simples])} ms do método simples mais rápido ({NOME[mais_rapido_simples].lower()}), cerca de {round(tempo[mais_rapido_simples] / tempo['mergesort'])} vezes mais. O quicksort faz mais comparações que o mergesort, mas copia menos ({br(o('quicksort')['movimentacoes'])} contra {br(o('mergesort')['movimentacoes'])} registros de 132 bytes) e não aloca memória. Por isso foi o mais rápido.</p>

<h2>4. Busca</h2>
<p>Com os mesmos lotes do E7, restritos aos <i>n</i> registros: os {br(N)} nomes do recorte (presentes) e os mesmos nomes com “#” no fim (ausentes). A sequencial roda na ordem do arquivo. A binária roda depois do mergesort por nome, com o índice montado.</p>
<div class="par">
<figure><img src="../figuras/G3_busca.png"></figure>
<figure><img src="../figuras/G5_equilibrio.png"></figure>
</div>
<table class="compacta">
<tr><th>n</th><th>seq. presentes</th><th>(n + 1)/2</th><th>seq. ausentes</th><th>bin. presentes</th><th>bin. ausentes</th><th>log₂ n</th></tr>
{tab_busca}
</table>
<ul class="denso">
<li><b>Sequencial:</b> com ausentes faz exatamente n acessos. Com presentes fica um pouco abaixo de (n + 1)/2 porque o acervo tem nomes repetidos, e a busca para na primeira ocorrência.</li>
<li><b>Binária:</b> fica perto de log₂ n. Com ausentes ela vai até o fim do intervalo (≈ log₂ n). Com presentes ela costuma achar um ou dois passos antes (≈ log₂ n − 1).</li>
</ul>
<p><b>Ponto de equilíbrio.</b> Ordenar por nome custa C(n) do mergesort, e cada busca binária economiza (sequencial − binária) acessos. Ordenar compensa a partir de k* = C(n) / (seq − bin) buscas:</p>
<table class="compacta">
<tr><th>n</th><th>C(n) do mergesort por nome</th><th>economia por busca</th><th>k*</th><th>compensa a partir de</th></tr>
{tab_eq}
</table>
<p>O k* cresce devagar com <i>n</i>: o numerador cresce como n log n e o denominador como n/2, então k* ≈ 2 log₂ n · constante. Mesmo com n = {br(N)}, ordenar compensa a partir de {eq_n['compensa_a_partir_de']} buscas.</p>

<h2>5. Conclusões</h2>
<p><b>Ordenação: recomendamos o mergesort</b> para este acervo.</p>
<ul class="denso">
<li>Fez o menor número de comparações em todos os tamanhos ({br(o('mergesort')['comparacoes'])} contra {br(o('quicksort')['comparacoes'])} do quicksort com n = {br(N)}). Isso pesa quando a chave é o nome, porque cada comparação é um <code>strcmp</code>.</li>
<li>É <b>estável</b>. No E6, ordenando por nome, o mergesort não inverteu nenhum dos 663 pares empatados, e os quicksorts inverteram mais de 300. No menu, isso preserva a ordem anterior quando se ordena por um critério e depois por outro.</li>
<li>Tem n log n garantido, enquanto o quicksort com pivô no primeiro elemento chegou a 12,5 milhões de comparações e 4.999 níveis de recursão no acervo já ordenado (E6). O custo é o vetor auxiliar de {br(132 * N)} bytes, pequeno para {br(N)} registros.</li>
<li>O quicksort com mediana de três foi o mais rápido ({br(tempo['quicksort'], 1)} ms contra {br(tempo['mergesort'], 1)} ms) e é a escolha se a memória extra for um problema. Os três métodos simples só servem para entradas pequenas ou quase ordenadas.</li>
</ul>
<p><b>Busca: recomendamos manter o acervo ordenado por nome e usar a binária</b> sempre que houver {eq_n['compensa_a_partir_de']} buscas ou mais entre duas mudanças no acervo. Com n = {br(N)}, ela faz cerca de {br(b('binaria')['acessos_presentes'], 0)} acessos, contra {br(b('sequencial')['acessos_presentes'], 0)} da sequencial. A remoção não tira o acervo de ordem. Já a inserção e o desfazer de uma remoção colocam o registro no fim da lista, e aí é preciso ordenar de novo. Para uso com muitas inserções e poucas consultas, a sequencial continua sendo a melhor opção. O sistema mostra o estado “ordenado por nome” no menu e oferece a ordenação antes da binária, para essa escolha ficar visível para quem usa.</p>
</body></html>
"""

with open(os.path.join(AQUI, "relatorio.html"), "w", encoding="utf-8") as fh:
    fh.write(html)
print("gravado: relatorio/relatorio.html")

chrome = shutil.which("google-chrome") or shutil.which("chromium") or shutil.which("chromium-browser")
if chrome is None:
    print("Chrome nao encontrado: abra relatorio/relatorio.html e imprima em PDF.")
else:
    saida = os.path.join(RAIZ, "relatorio.pdf")
    subprocess.run([chrome, "--headless", "--disable-gpu", "--no-pdf-header-footer",
                    f"--print-to-pdf={saida}", "file://" + os.path.join(AQUI, "relatorio.html")],
                   check=True, capture_output=True)
    print("gravado: relatorio.pdf")
