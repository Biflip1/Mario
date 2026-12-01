#ifndef CONFIGURACOES_H
#define CONFIGURACOES_H

// dimensões da matriz e da janela de visão
#define LINHAS 15 
#define COLUNAS_MUNDO 90 
#define JANELA_COLUNAS 40

// cofigurações gerais do jogo
#define TOTAL_INIMIGOS 6 
#define VIDAS_INICIAIS 3 
#define ATRASO_FRAME_MS 110 
#define DURACAO_ESTRELA 40

// símbolos
#define SIMBOLO_VAZIO ' '
#define SIMBOLO_CHAO '#'
#define SIMBOLO_BLOCO_INTERROGACAO '?'
#define SIMBOLO_BLOCO_USADO '='
#define SIMBOLO_MOEDA '.'
#define SIMBOLO_COGUMELO 'C'
#define SIMBOLO_ESTRELA '*'
#define SIMBOLO_FIM_FASE '|'
#define SIMBOLO_MARIO 'M'
#define SIMBOLO_MARIO_PEQUENO 'm'
#define SIMBOLO_GOOMBA 'G'
#define SIMBOLO_KOOPA 'K'
#define SIMBOLO_BOSS 'B'

enum EstadoJogo { 
    ESTADO_JOGANDO, 
    ESTADO_VITORIA, 
    ESTADO_DERROTA 
};

// CONFIGURACOES_H (ENCERRA)
#endif

