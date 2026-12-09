/* main.c -- E8 - Sistema integrado.
 *
 *   ./acervo                 abre o menu
 *   ./acervo --experimento   roda so o experimento (opcao 10) e grava os CSV
 */

#include <stdio.h>
#include <string.h>
#include "acervo.h"
#include "experimento.h"
#include "menu.h"

int main(int argc, char *argv[])
{
    if (argc > 1 && strcmp(argv[1], "--experimento") == 0)
    {
        int ret = experimento_executa(ARQUIVO_ACERVO);
        printf("Nos vivos -- acervo: %ld\n", acervo_nos_vivos());
        return ret;
    }
    if (argc > 1)
    {
        printf("Uso: %s [--experimento]\n", argv[0]);
        return 1;
    }
    return menu_executa();
}
