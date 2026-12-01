// Lógica do cenário e câmera

#include <stdio.h>
#include <string.h>
#include "mapa.h"

void inicializar_mapa(char grade[LINHAS][COLUNAS_MUNDO]) {
    const char *layout_base[LINHAS] = {
        "                                                                                          ",
        "                                                                                          ",
        "                                      . . .                                               ",
        "                                     #######                                              ",
        "                                                                                          ",
        "                  ?   . . .                                       ?                       ",
        "                     #######                                    #####                     ",
        "                                                                                          ",
        "            ?                                         . . .                               ",
        "                                                     #######                       |      ",
        "                                                                                  ###     ",
        "                                                                                 #####    ",
        "##################################     #######################     #######################",
        "##################################     #######################     #######################",
        "##################################     #######################     #######################"
    };

    for (int i = 0; i < LINHAS; i++) {
        memcpy(grade[i], layout_base[i], COLUNAS_MUNDO);
    }
}

int eh_solido(char grade[LINHAS][COLUNAS_MUNDO], int lin, int col) {
    // 1. permitir a queda
    if (lin >= LINHAS) {
        return 0;
    }

    // 2. Bateu no teto ou nas paredes laterais do mundo: é sólido
    if (lin < 0 || col < 0 || col >= COLUNAS_MUNDO) {
        return 1;
    }

    // 3. Verifica se o bloco naquela posição é sólido
    char bloco = grade[lin][col];
    if (bloco == SIMBOLO_CHAO || bloco == SIMBOLO_BLOCO_INTERROGACAO || bloco == SIMBOLO_BLOCO_USADO) {
        return 1;
    }

    return 0;
}

void desenhar_mapa(char grade[LINHAS][COLUNAS_MUNDO], const Mario *m, const Inimigo inimigos[], int total_inimigos) {
    printf("\033[H");

    int cam_col = m->coluna - (JANELA_COLUNAS / 3);
    if (cam_col < 0) cam_col = 0;
    if (cam_col > COLUNAS_MUNDO - JANELA_COLUNAS) cam_col = COLUNAS_MUNDO - JANELA_COLUNAS;

    const char *texto_estado = "PEQUENO";
    if (m->ciclos_estrela > 0) {
        texto_estado = "ESTRELA";
    } else if (m->grande) {
        texto_estado = "SUPER";
    }

    printf("PONTOS: %05d | MOEDAS: %02d | VIDAS: %d | ESTADO: %-7s\n",
           m->pontuacao, m->moedas, m->vidas, texto_estado);

    for (int l = 0; l < LINHAS; l++) {
        for (int c = cam_col; c < cam_col + JANELA_COLUNAS; c++) {
            char caractere_tela = grade[l][c];

            for (int i = 0; i < total_inimigos; i++) {
                if (inimigos[i].ativo && inimigos[i].linha == l && inimigos[i].coluna == c) {
                    caractere_tela = inimigos[i].tipo;
                    break;
                }
            }

            if (m->linha == l && m->coluna == c) {
                caractere_tela = m->grande ? SIMBOLO_MARIO : SIMBOLO_MARIO_PEQUENO;
            }

            putchar(caractere_tela);
        }
        putchar('\n');
    }
}

