# Super Mario World - Terminal Edition (C)

Projeto desenvolvido em Linguagem C para a disciplina acadêmica (UniAteneu), implementando um jogo de plataforma *side-scroller* no terminal com arquitetura modular, física de gravidade/pulo, inteligência artificial de inimigos e persistência de ranking.

## Estrutura do Projeto

- `configuracoes.h`: Constantes de dimensão, tempo de frame, símbolos ASCII e `enum EstadoJogo`.
- `mapa.h` / `mapa.c`: Matriz 2D da fase (`15x90`), verificação de colisão sólida e câmera *side-scroller* (`40` colunas visíveis).
- `entidades.h` / `entidades.c`: Estruturas `Mario` e `Inimigo`, física de pulo/gravidade, blocos `?`, power-ups (Cogumelo e Estrela) e IA de patrulha.
- `main.c`: *Game Loop* multiplataforma (Windows e Linux), leitura de teclado não bloqueante e gravação de histórico em `ranking.txt`.
- `Makefile`: Automação da compilação com padrão C11 e flags estritas (`-Wall -Wextra`).

## Como Compilar e Executar

### Usando Make:
```bash
make
./super_mario      # No Linux/Mac
.\super_mario.exe  # No Windows
```

### Compilação Manual (GCC):
```bash
gcc main.c mapa.c entidades.c -o super_mario -std=c11 -Wall -Wextra
```

## Controles

- **`A`**: Mover para a esquerda
- **`D`**: Mover para a direita
- **`W`** ou **`Espaço`**: Pular
- **`Q`**: Encerrar a partida
