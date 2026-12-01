#ifndef ENTIDADES_H
#define ENTIDADES_H

#include "configuracoes.h"

typedef struct {
    int linha;
    int coluna;
    int vel_y;    
    int no_chao;       
    int grande;         
    int ciclos_estrela; 
    int ciclos_invuln;
    int pontuacao;
    int moedas;
    int vidas;
} Mario;

typedef struct {
    int linha;
    int coluna;
    int dir_col; 
    char tipo;  
    int hp;      
    int ativo; 
} Inimigo;

void inicializar_entidades(Mario *m, Inimigo inimigos[]);

// Processa entrada do teclado, gravidade, pulo, blocos '?' e coleta de itens
void atualizar_mario(Mario *m, char grade[LINHAS][COLUNAS_MUNDO], char tecla, enum EstadoJogo *estado);

// Move os inimigos
void atualizar_inimigos(Inimigo inimigos[], int total_inimigos, char grade[LINHAS][COLUNAS_MUNDO]);

// Verifica colisões entre o Mario e os inimigos
void verificar_colisoes(Mario *m, Inimigo inimigos[], int total_inimigos, enum EstadoJogo *estado);

#endif
