// funções dos mapas

#ifndef MAPA_H
#define MAPA_H

#include "configuracoes.h"
#include "entidades.h" 

// Copia o desenho inicial da fase para a matriz do jogo
void inicializar_mapa(char grade[LINHAS][COLUNAS_MUNDO]);

// Verifica se uma posição (linha, coluna) bloqueia o movimento (retorna 1) ou é livre (retorna 0)
int eh_solido(char grade[LINHAS][COLUNAS_MUNDO], int lin, int col);

// Atualiza o HUD e desenha a fatia visível da fase com a câmera acompanhando o Mario
void desenhar_mapa(char grade[LINHAS][COLUNAS_MUNDO], const Mario *m, const Inimigo inimigos[], int total_inimigos);

#endif // MAPA_H (Encerra)