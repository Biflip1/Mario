#include <stdio.h>
#include <stdlib.h>
#include "configuracoes.h"
#include "mapa.h"
#include "entidades.h"

// Compatibilidade Multiplataforma (Windows vs Linux/Mac)
#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
    #define DORMIR_MS(ms) Sleep(ms)
    char ler_tecla(void) { return _kbhit() ? (char)_getch() : '\0'; }
    void configurar_terminal(int ativar) { (void)ativar; system("cls"); }
#else
    #include <unistd.h>
    #include <termios.h>
    #include <fcntl.h>
    #define DORMIR_MS(ms) usleep((ms) * 1000)

    void configurar_terminal(int ativar) {
        static struct termios antigo, novo;
        if (ativar) {
            tcgetattr(STDIN_FILENO, &antigo);
            novo = antigo;
            novo.c_lflag &= ~(ICANON | ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &novo);
            fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);
            printf("\033[2J");
        } else {
            tcsetattr(STDIN_FILENO, TCSANOW, &antigo);
        }
    }

    char ler_tecla(void) {
        char c = '\0';
        return (read(STDIN_FILENO, &c, 1) > 0) ? c : '\0';
    }
#endif

// Persistência do Ranking em arquivo local
void salvar_e_exibir_ranking(int pontuacao, int moedas) {
    char nome[30];
    printf("\nDigite seu nome (sem espacos) para o Ranking: ");
    if (scanf("%29s", nome) == 1) {
        FILE *arq = fopen("ranking.txt", "a");
        if (arq) {
            fprintf(arq, "%-15s | Pontos: %05d | Moedas: %02d\n", nome, pontuacao, moedas);
            fclose(arq);
        }
    }

    printf("\n=== HISTORICO DE PARTIDAS (ranking.txt) ===\n");
    FILE *arq = fopen("ranking.txt", "r");
    if (arq) {
        char linha[100];
        while (fgets(linha, sizeof(linha), arq)) printf("%s", linha);
        fclose(arq);
    }
}

int main(void) {
    char grade[LINHAS][COLUNAS_MUNDO];
    Mario mario;
    Inimigo inimigos[TOTAL_INIMIGOS];
    enum EstadoJogo estado = ESTADO_JOGANDO;

    inicializar_mapa(grade);
    inicializar_entidades(&mario, inimigos);
    configurar_terminal(1);

    // Game Loop Principal
    while (estado == ESTADO_JOGANDO) {
        char tecla = ler_tecla();
        if (tecla == 'q' || tecla == 'Q') break;

        atualizar_mario(&mario, grade, tecla, &estado);
        atualizar_inimigos(inimigos, TOTAL_INIMIGOS, grade);
        verificar_colisoes(&mario, inimigos, TOTAL_INIMIGOS, &estado);

        desenhar_mapa(grade, &mario, inimigos, TOTAL_INIMIGOS);
        DORMIR_MS(ATRASO_FRAME_MS);
    }

    configurar_terminal(0);

    if (estado == ESTADO_VITORIA)      printf("\nPARABENS! Voce cruzou o Giant Gate e zerou a fase!\n");
    else if (estado == ESTADO_DERROTA) printf("\nGAME OVER! Suas vidas acabaram.\n");
    else                               printf("\nJogo encerrado pelo jogador.\n");

    printf("Pontuacao Final: %d | Moedas: %d\n", mario.pontuacao, mario.moedas);
    salvar_e_exibir_ranking(mario.pontuacao, mario.moedas);

    return 0;
}
