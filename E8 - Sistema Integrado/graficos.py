#!/usr/bin/env python3
"""graficos.py -- E8 - Sistema integrado.

Gera os graficos do relatorio a partir dos CSV gravados pela opcao
"Executar experimento" (ou ./acervo --experimento). Nenhum numero e
digitado a mao: tudo sai de ordenacao.csv, busca.csv e equilibrio.csv.

    python3 graficos.py

Saida, na pasta figuras/:
    G1_comparacoes.png   C(n) x n, cinco metodos, eixo y em log
    G2_tempo.png         tempo x n, cinco metodos
    G3_busca.png         acessos medios x n, nomes presentes
    G4_razao.png         C(n) / f(n) x n, f = n^2 ou n log2 n
    G5_equilibrio.png    k* x n (ponto de equilibrio entre ordenar e buscar)
Tambem imprime as tabelas usadas no relatorio.
"""

import csv
import math
import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

PASTA = os.path.dirname(os.path.abspath(__file__))
FIGURAS = os.path.join(PASTA, "figuras")

# Uma cor e um marcador fixos por metodo, iguais em todos os graficos.
METODOS = ["selecao", "bolha", "insercao", "mergesort", "quicksort"]
ROTULO = {"selecao": "Seleção", "bolha": "Bolha", "insercao": "Inserção",
          "mergesort": "Mergesort", "quicksort": "Quicksort (mediana de 3)",
          "sequencial": "Sequencial", "binaria": "Binária"}
COR = {"selecao": "#f47230", "bolha": "#f2a600", "insercao": "#257de0",
       "mergesort": "#00b894", "quicksort": "#6a4ce2",
       "sequencial": "#f47230", "binaria": "#257de0"}
MARCADOR = {"selecao": "o", "bolha": "s", "insercao": "^", "mergesort": "D",
            "quicksort": "v", "sequencial": "o", "binaria": "s"}

# Ordem de complexidade de C(n) de cada metodo.
QUADRATICOS = {"selecao", "bolha", "insercao"}


def f_teorica(metodo, n):
    return n * n if metodo in QUADRATICOS else n * math.log2(n)


def nome_f(metodo):
    return "n²" if metodo in QUADRATICOS else "n log₂ n"


def le_csv(nome):
    with open(os.path.join(PASTA, nome), newline="", encoding="utf-8") as f:
        linhas = list(csv.DictReader(f, delimiter=";"))
    for l in linhas:
        for k, v in l.items():
            if k != "metodo":
                l[k] = float(v) if "." in v else int(v)
    return linhas


def series(linhas, campo):
    """{metodo: ([n...], [valor...])}, na ordem crescente de n."""
    s = {}
    for l in sorted(linhas, key=lambda l: l["n"]):
        xs, ys = s.setdefault(l["metodo"], ([], []))
        xs.append(l["n"])
        ys.append(l[campo])
    return s


def estilo(ax, titulo, ylabel, log=False):
    ax.set_title(titulo, fontsize=12, loc="left", fontweight="bold")
    ax.set_xlabel("n (primeiros registros do acervo.txt)")
    ax.set_ylabel(ylabel)
    if log:
        ax.set_yscale("log")
    ax.grid(True, which="major", color="#e3e3e3", linewidth=0.8)
    ax.grid(True, which="minor", color="#f1f1f1", linewidth=0.5)
    for lado in ("top", "right"):
        ax.spines[lado].set_visible(False)
    ax.set_xticks([1000, 2000, 3000, 4000, 5000])
    ax.set_xticklabels(["1.000", "2.000", "3.000", "4.000", "5.000"])


def linha(ax, metodo, xs, ys, rotulo=None):
    # A selecao e a bolha fazem quase o mesmo C(n): a selecao vai tracejada e
    # com marcador vazado por cima, para nao sumir embaixo da bolha.
    extra = {"linestyle": "--", "markerfacecolor": "white", "markersize": 8, "zorder": 3} \
        if metodo == "selecao" else {"markersize": 6}
    ax.plot(xs, ys, color=COR[metodo], marker=MARCADOR[metodo], linewidth=2,
            label=rotulo or ROTULO[metodo], **extra)


def salva(fig, nome):
    os.makedirs(FIGURAS, exist_ok=True)
    fig.tight_layout()
    caminho = os.path.join(FIGURAS, nome)
    fig.savefig(caminho, dpi=200)
    plt.close(fig)
    print("gravado:", os.path.relpath(caminho, PASTA))


def fmt(v, casas=0):
    s = f"{v:,.{casas}f}"
    return s.replace(",", "X").replace(".", ",").replace("X", ".")


def main():
    ordenacao = le_csv("ordenacao.csv")
    busca = le_csv("busca.csv")
    equilibrio = le_csv("equilibrio.csv") if os.path.exists(os.path.join(PASTA, "equilibrio.csv")) else []

    # G1: C(n), escala log
    fig, ax = plt.subplots(figsize=(7, 4.4))
    for m, (xs, ys) in series(ordenacao, "comparacoes").items():
        linha(ax, m, xs, ys)
    estilo(ax, "G1 · Comparações C(n) em função de n", "C(n) (escala log)", log=True)
    ax.legend(frameon=False, fontsize=9)
    salva(fig, "G1_comparacoes.png")

    # G2: tempo
    fig, ax = plt.subplots(figsize=(7, 4.4))
    for m, (xs, ys) in series(ordenacao, "tempo_ms").items():
        linha(ax, m, xs, ys)
    estilo(ax, "G2 · Tempo de CPU em função de n", "tempo (ms, escala log)", log=True)
    ax.legend(frameon=False, fontsize=9)
    salva(fig, "G2_tempo.png")

    # G3: acessos medios com nomes presentes, com as curvas teoricas
    fig, ax = plt.subplots(figsize=(7, 4.4))
    for m, (xs, ys) in series(busca, "acessos_presentes").items():
        linha(ax, m, xs, ys)
    ns = sorted({l["n"] for l in busca})
    ax.plot(ns, [(n + 1) / 2 for n in ns], color="#888888", linestyle="--", linewidth=1.2,
            label="(n + 1)/2 (teoria, sequencial)")
    ax.plot(ns, [math.log2(n) for n in ns], color="#888888", linestyle=":", linewidth=1.5,
            label="log₂ n (teoria, binária)")
    estilo(ax, "G3 · Acessos médios por busca (nomes presentes)", "acessos (escala log)", log=True)
    ax.legend(frameon=False, fontsize=9)
    salva(fig, "G3_busca.png")

    # G4: C(n) / f(n)
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(9, 4.2))
    s = series(ordenacao, "comparacoes")
    for m, (xs, ys) in s.items():
        ax = ax1 if m in QUADRATICOS else ax2
        linha(ax, m, xs, [c / f_teorica(m, n) for n, c in zip(xs, ys)])
    estilo(ax1, "G4 · C(n) / n²", "razão")
    estilo(ax2, "C(n) / (n log₂ n)", "razão")
    ax1.axhline(0.5, color="#888888", linestyle="--", linewidth=1)
    ax1.axhline(0.25, color="#888888", linestyle=":", linewidth=1)
    ax1.text(5000, 0.51, "1/2", ha="right", va="bottom", fontsize=8, color="#666666")
    ax1.text(5000, 0.26, "1/4", ha="right", va="bottom", fontsize=8, color="#666666")
    ax2.axhline(1.386, color="#888888", linestyle="--", linewidth=1)
    ax2.text(5000, 1.40, "1,386 (quicksort, caso médio)", ha="right", va="bottom", fontsize=8, color="#666666")
    ax2.axhline(1.0, color="#888888", linestyle=":", linewidth=1)
    ax1.set_ylim(0, 0.6)
    ax2.set_ylim(0, 1.6)
    for ax in (ax1, ax2):
        ax.legend(frameon=False, fontsize=8, loc="lower right")
    salva(fig, "G4_razao.png")

    # G5 (extra): ponto de equilibrio
    if equilibrio:
        fig, ax = plt.subplots(figsize=(7, 3.6))
        xs = [l["n"] for l in equilibrio]
        ax.plot(xs, [l["k_estrela"] for l in equilibrio], color="#257de0", marker="o", linewidth=2)
        for l in equilibrio:
            ax.annotate(fmt(l["k_estrela"], 2), (l["n"], l["k_estrela"]), textcoords="offset points",
                        xytext=(0, 8), ha="center", fontsize=8)
        estilo(ax, "G5 · Ponto de equilíbrio k* entre ordenar e buscar", "k* (buscas)")
        ax.set_ylim(0, max(l["k_estrela"] for l in equilibrio) * 1.25)
        salva(fig, "G5_equilibrio.png")

    # Tabelas para o relatorio
    print("\nTabela de n = 5.000 (ordenacao)")
    print(f"{'metodo':<11}{'C(n)':>13}{'M(n)':>13}{'tempo (ms)':>12}{'C/f(n)':>9}  f(n)")
    for l in ordenacao:
        if l["n"] == 5000:
            r = l["comparacoes"] / f_teorica(l["metodo"], 5000)
            print(f"{l['metodo']:<11}{l['comparacoes']:>13}{l['movimentacoes']:>13}{l['tempo_ms']:>12.3f}"
                  f"{r:>9.3f}  {nome_f(l['metodo'])}")
    print("\nRazao C(n)/f(n) por n")
    print("metodo     " + "".join(f"{n:>9}" for n in ns))
    for m in METODOS:
        xs, ys = s[m]
        print(f"{m:<11}" + "".join(f"{c / f_teorica(m, n):>9.4f}" for n, c in zip(xs, ys)))
    if equilibrio:
        print("\nPonto de equilibrio")
        for l in equilibrio:
            print(f"n = {l['n']}: k* = {l['comparacoes_ordenar_nome']} / ({l['acessos_sequencial']} - "
                  f"{l['acessos_binaria']}) = {l['k_estrela']:.2f} -> compensa a partir de "
                  f"{l['compensa_a_partir_de']} buscas")


if __name__ == "__main__":
    main()
