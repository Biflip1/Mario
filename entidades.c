#include <stdlib.h>
#include "entidades.h"
#include "mapa.h"

static void perder_vida_ou_resetar(Mario *m, enum EstadoJogo *estado) {
    if (--m->vidas <= 0) {
        *estado = ESTADO_DERROTA;
    } else {
        m->linha = 11; m->coluna = 2; m->vel_y = 0; m->no_chao = 1;
        m->grande = 0; m->ciclos_estrela = 0; m->ciclos_invuln = 12;
    }
}

static void verificar_coleta(Mario *m, char grade[LINHAS][COLUNAS_MUNDO], enum EstadoJogo *estado) {
    if (m->linha < 0 || m->linha >= LINHAS || m->coluna < 0 || m->coluna >= COLUNAS_MUNDO) return;
    char *cel = &grade[m->linha][m->coluna];

    if (*cel == SIMBOLO_MOEDA)         { m->moedas++; m->pontuacao += 10; *cel = SIMBOLO_VAZIO; }
    else if (*cel == SIMBOLO_COGUMELO) { m->grande = 1; m->pontuacao += 100; *cel = SIMBOLO_VAZIO; }
    else if (*cel == SIMBOLO_ESTRELA)  { m->ciclos_estrela = DURACAO_ESTRELA; m->pontuacao += 100; *cel = SIMBOLO_VAZIO; }
    else if (*cel == SIMBOLO_FIM_FASE) { m->pontuacao += 500; *estado = ESTADO_VITORIA; }
}

void inicializar_entidades(Mario *m, Inimigo inimigos[]) {
    *m = (Mario){11, 2, 0, 1, 0, 0, 0, 0, 0, VIDAS_INICIAIS};
    Inimigo base[TOTAL_INIMIGOS] = {
        {11, 15, -1, SIMBOLO_GOOMBA, 1, 1}, {11, 28, -1, SIMBOLO_KOOPA,  1, 1},
        {8,  23,  1, SIMBOLO_GOOMBA, 1, 1}, {11, 48, -1, SIMBOLO_KOOPA,  1, 1},
        {11, 58, -1, SIMBOLO_GOOMBA, 1, 1}, {11, 78, -1, SIMBOLO_BOSS,   3, 1}
    };
    for (int i = 0; i < TOTAL_INIMIGOS; i++) inimigos[i] = base[i];
}

void atualizar_mario(Mario *m, char grade[LINHAS][COLUNAS_MUNDO], char tecla, enum EstadoJogo *estado) {
    if (m->ciclos_estrela > 0) m->ciclos_estrela--;
    if (m->ciclos_invuln > 0) m->ciclos_invuln--;

    // Movimento lateral ('a' ou 'd') e Pulo ('w' ou ' ')
    int nova_col = m->coluna + (tecla == 'd' || tecla == 'D') - (tecla == 'a' || tecla == 'A');
    if (nova_col != m->coluna && !eh_solido(grade, m->linha, nova_col)) {
        m->coluna = nova_col;
        verificar_coleta(m, grade, estado);
    }
    if ((tecla == 'w' || tecla == 'W' || tecla == ' ') && m->no_chao) {
        m->vel_y = -3;
        m->no_chao = 0;
    }

    // Física vertical passo a passo
    int dir_y = (m->vel_y < 0) ? -1 : 1;
    for (int i = 0; i < abs(m->vel_y); i++) {
        int prox_l = m->linha + dir_y;
        if (eh_solido(grade, prox_l, m->coluna)) {
            if (dir_y < 0 && prox_l >= 0 && grade[prox_l][m->coluna] == SIMBOLO_BLOCO_INTERROGACAO) {
                grade[prox_l][m->coluna] = SIMBOLO_BLOCO_USADO;
                if (prox_l > 0 && grade[prox_l - 1][m->coluna] == SIMBOLO_VAZIO)
                    grade[prox_l - 1][m->coluna] = m->grande ? SIMBOLO_ESTRELA : SIMBOLO_COGUMELO;
            } else if (dir_y > 0) {
                m->no_chao = 1;
            }
            m->vel_y = 0;
            break;
        }
        m->linha = prox_l;
        verificar_coleta(m, grade, estado);
    }

    // Gravidade e queda em buracos
    if (!eh_solido(grade, m->linha + 1, m->coluna)) {
        m->no_chao = 0;
        if (m->vel_y < 3) m->vel_y++;
    } else if (m->vel_y >= 0) {
        m->no_chao = 1;
        m->vel_y = 0;
    }
    if (m->linha >= LINHAS) perder_vida_ou_resetar(m, estado);
}

void atualizar_inimigos(Inimigo inimigos[], int total_inimigos, char grade[LINHAS][COLUNAS_MUNDO]) {
    for (int i = 0; i < total_inimigos; i++) {
        if (!inimigos[i].ativo) continue;
        int prox_c = inimigos[i].coluna + inimigos[i].dir_col;
        if (eh_solido(grade, inimigos[i].linha, prox_c) || !eh_solido(grade, inimigos[i].linha + 1, prox_c))
            inimigos[i].dir_col *= -1;
        else
            inimigos[i].coluna = prox_c;
    }
}

void verificar_colisoes(Mario *m, Inimigo inimigos[], int total_inimigos, enum EstadoJogo *estado) {
    for (int i = 0; i < total_inimigos; i++) {
        if (!inimigos[i].ativo || m->linha != inimigos[i].linha || m->coluna != inimigos[i].coluna) continue;

        if (m->ciclos_estrela > 0) {
            inimigos[i].ativo = 0;
            m->pontuacao += 200;
        } else if (m->vel_y > 0) {
            m->vel_y = -2; m->no_chao = 0;
            if (--inimigos[i].hp <= 0) {
                inimigos[i].ativo = 0;
                m->pontuacao += (inimigos[i].tipo == SIMBOLO_BOSS) ? 500 : 100;
            } else {
                m->pontuacao += 100;
            }
        } else if (m->ciclos_invuln == 0) {
            if (m->grande) { m->grande = 0; m->ciclos_invuln = 12; }
            else perder_vida_ou_resetar(m, estado);
        }
    }
}
