"""
Video Game Sales dataset
Zenodo record 5898311: https://zenodo.org/records/5898311/files/vgsales.csv

 vgsales_original.csv deve estar no mesmo diretório 

baixar em: https://zenodo.org/records/5898311/files/vgsales.csv?download=1).
"""

import csv
import random

ORIGINAL_FILE = "vgsales_original.csv"
OUTPUT_FILE = "acervo.txt"
N_REGISTROS = 5000
SEED = 42


def limpar_campo_texto(valor):
    valor = valor.replace(";", ",")
    valor = valor.replace('"', "")
    valor = valor.replace("\n", " ").replace("\r", " ")
    return valor.strip()


def carregar_registros_validos(caminho):
    registros = []
    with open(caminho, encoding="utf-8", errors="replace", newline="") as f:
        leitor = csv.DictReader(f)
        for linha in leitor:
            nome = (linha.get("Name") or "").strip()
            ano = (linha.get("Year") or "").strip()
            valor = (linha.get("Global_Sales") or "").strip()
            categoria = (linha.get("Genre") or "").strip()

            if not nome or not ano or not categoria or not valor:
                continue
            if ano in ("N/A",) or valor in ("N/A",):
                continue
            try:
                ano_int = int(float(ano))
                valor_float = float(valor)
            except ValueError:
                continue

            registros.append(
                {
                    "nome": limpar_campo_texto(nome),
                    "ano": ano_int,
                    "valor": valor_float,
                    "categoria": limpar_campo_texto(categoria),
                }
            )
    return registros


def amostragem_estratificada(registros, n_total, seed):
    
    """Selecionar amostra proporcionalmente por categoria, preservando a
    diversidade de generos e evitando ordem
    (o CSV original vem ordenado por Global_Sales decrescente)."""

    rng = random.Random(seed)

    por_categoria = {}
    for r in registros:
        por_categoria.setdefault(r["categoria"], []).append(r)

    total = len(registros)
    amostra = []
    faltantes = n_total

    categorias = sorted(por_categoria.keys())
    for i, cat in enumerate(categorias):
        itens = por_categoria[cat]
        rng.shuffle(itens)
        if i == len(categorias) - 1:
            qtd = faltantes
        else:
            qtd = round(n_total * len(itens) / total)
            qtd = min(qtd, len(itens), faltantes)
        amostra.extend(itens[:qtd])
        faltantes -= qtd

    if len(amostra) < n_total:
        usados = set(id(r) for r in amostra)
        restantes = [r for r in registros if id(r) not in usados]
        rng.shuffle(restantes)
        amostra.extend(restantes[: n_total - len(amostra)])

    rng.shuffle(amostra)
    return amostra[:n_total]


def main():
    registros = carregar_registros_validos(ORIGINAL_FILE)
    assert len(registros) >= N_REGISTROS, "registros validos insuficientes"

    amostra = amostragem_estratificada(registros, N_REGISTROS, SEED)
    assert len(amostra) == N_REGISTROS

    with open(OUTPUT_FILE, "w", encoding="utf-8", newline="\n") as f:
        for i, r in enumerate(amostra, start=1):
            linha = f'{i};{r["nome"]};{r["ano"]};{r["valor"]};{r["categoria"]}'
            f.write(linha + "\n")

    with open(OUTPUT_FILE, encoding="utf-8") as f:
        linhas = f.readlines()

    assert len(linhas) == N_REGISTROS, "numero de linhas incorreto"

    for linha in linhas:
        linha = linha.rstrip("\n")
        assert '"' not in linha, "aspas encontradas em uma linha"
        campos = linha.split(";")
        assert len(campos) == 5, f"linha com numero de campos invalido: {linha}"
        _id, nome, ano, valor, categoria = campos
        assert _id.isdigit()
        assert nome.strip() != ""
        assert ano.strip() != "" and ano.lstrip("-").isdigit()
        assert valor.strip() != ""
        float(valor)  # dispara ValueError se nao for numero
        assert categoria.strip() != ""

    print(f"{OUTPUT_FILE} gerado com sucesso: {len(linhas)} registros.")


if __name__ == "__main__":
    main()
