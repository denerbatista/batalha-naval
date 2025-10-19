/**
 * 🛳️ Jogo de Batalha Naval (C)
 * 
 * Implementação em três níveis, conforme o PDF:
 *  - Nível Novato: tabuleiro 10x10; 2 navios de tamanho 3 (1 horizontal, 1 vertical), valor 3.
 *  - Nível Aventureiro: tabuleiro 10x10; 4 navios de tamanho 3 (2 HV, 2 diagonais), valor 3.
 *  - Nível Mestre: habilidades especiais (Cone, Cruz, Octaedro) como matrizes 5x5 de 0/1
 *                  sobrepostas ao tabuleiro (valor 5), mantendo navios como 3.
 *
 * Regras e simplificações:
 *  - Coordenadas definidas em código (sem input).
 *  - Validação de limites e sobreposição simples.
 *  - Impressão clara do tabuleiro com legenda.
 */

#include <stdio.h>
#include <string.h>

/* =====================
   Constantes do tabuleiro
   ===================== */
#define SIZE 10
#define EMPTY 0
#define SHIP  3
#define AOE   5

/* ================
   Funções utilitárias
   ================ */
void clear_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(int board[SIZE][SIZE], const char* title) {
    printf("\n%s\n", title);
    printf("    ");
    for (int c = 0; c < SIZE; c++) printf("%2d ", c);
    printf("\n");
    printf("   +");
    for (int c = 0; c < SIZE; c++) printf("---");
    printf("+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%2d |", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("|\n");
    }
    printf("   +");
    for (int c = 0; c < SIZE; c++) printf("---");
    printf("+\n");
    printf("Legenda: 0=Água  3=Navio  5=Área de habilidade\n");
}

/* =======================
   Posicionamento de navios
   ======================= */

/* HV: horizontal==1 coloca à direita; horizontal==0 coloca para baixo */
int place_ship_hv(int board[SIZE][SIZE], int row, int col, int length, int horizontal) {
    if (horizontal) {
        if (col + length > SIZE) return 0; /* fora do tabuleiro */
        for (int j = 0; j < length; j++) {
            if (board[row][col + j] == SHIP) return 0; /* sobreposição */
        }
        for (int j = 0; j < length; j++) board[row][col + j] = SHIP;
    } else {
        if (row + length > SIZE) return 0;
        for (int i = 0; i < length; i++) {
            if (board[row + i][col] == SHIP) return 0;
        }
        for (int i = 0; i < length; i++) board[row + i][col] = SHIP;
    }
    return 1;
}

/* Diagonal principal (↘): incrementa linha e coluna */
int place_ship_diag_main(int board[SIZE][SIZE], int row, int col, int length) {
    if (row + length > SIZE || col + length > SIZE) return 0;
    for (int k = 0; k < length; k++) {
        if (board[row + k][col + k] == SHIP) return 0;
    }
    for (int k = 0; k < length; k++) board[row + k][col + k] = SHIP;
    return 1;
}

/* Diagonal secundária (↙): incrementa linha e decrementa coluna */
int place_ship_diag_anti(int board[SIZE][SIZE], int row, int col, int length) {
    if (row + length > SIZE || col - (length - 1) < 0) return 0;
    for (int k = 0; k < length; k++) {
        if (board[row + k][col - k] == SHIP) return 0;
    }
    for (int k = 0; k < length; k++) board[row + k][col - k] = SHIP;
    return 1;
}

/* ==================
   Matrizes de Habilidade
   ================== */

/* size deve ser ímpar. Gera cone voltado para baixo: apex em (0, mid), expande até base. */
void build_cone(int size, int out[size][size]) {
    int mid = size / 2;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            out[i][j] = ( (j >= mid - i) && (j <= mid + i) ) ? 1 : 0;
        }
    }
}

/* Cruz com linhas e colunas centrais = 1 */
void build_cross(int size, int out[size][size]) {
    int mid = size / 2;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            out[i][j] = (i == mid || j == mid) ? 1 : 0;
        }
    }
}

/* Octaedro (losango) com distância de Manhattan <= mid */
void build_octahedron(int size, int out[size][size]) {
    int mid = size / 2;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int di = i - mid; if (di < 0) di = -di;
            int dj = j - mid; if (dj < 0) dj = -dj;
            out[i][j] = ((di + dj) <= mid) ? 1 : 0;
        }
    }
}

/* Sobrepõe matriz de habilidade (size x size) no centro (originRow, originCol) do tabuleiro.
   Marca AOE (5) apenas onde for 1 e NÃO houver navio (3). */
void overlay_ability(int board[SIZE][SIZE], int size, int ability[size][size], int originRow, int originCol) {
    int mid = size / 2;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (ability[i][j] != 1) continue;
            int br = originRow + (i - mid);
            int bc = originCol + (j - mid);
            if (br < 0 || br >= SIZE || bc < 0 || bc >= SIZE) continue; /* respeita limites */
            if (board[br][bc] != SHIP) board[br][bc] = AOE;
        }
    }
}

/* =================
   Nível Novato
   ================= */
void nivel_novato(void) {
    int board[SIZE][SIZE];
    clear_board(board);

    /* Dois navios tamanho 3: um horizontal e um vertical */
    int ok1 = place_ship_hv(board, 2, 2, 3, 1);  /* horizontal a partir (2,2) */
    int ok2 = place_ship_hv(board, 5, 6, 3, 0);  /* vertical a partir (5,6) */

    if (!ok1 || !ok2) {
        printf("Falha ao posicionar navios no Nível Novato (verifique coordenadas).\n");
    }

    print_board(board, "=== Nível Novato: Dois navios (HV) ===");
}

/* =================
   Nível Aventureiro
   ================= */
void nivel_aventureiro(void) {
    int board[SIZE][SIZE];
    clear_board(board);

    /* Quatro navios tamanho 3: 2 HV, 2 diagonais */
    int ok = 1;
    ok = ok && place_ship_hv(board, 1, 1, 3, 1);      /* horizontal */
    ok = ok && place_ship_hv(board, 7, 0, 3, 1);      /* horizontal */
    ok = ok && place_ship_diag_main(board, 3, 3, 3);  /* diagonal principal */
    ok = ok && place_ship_diag_anti(board, 0, 9, 3);  /* diagonal secundária */

    if (!ok) {
        printf("Falha ao posicionar todos os navios no Nível Aventureiro (sobreposição/limites).\n");
    }

    print_board(board, "=== Nível Aventureiro: 4 navios (2 HV + 2 diagonais) ===");
}

/* ===============
   Nível Mestre
   =============== */
void nivel_mestre(void) {
    int board[SIZE][SIZE];
    clear_board(board);

    /* Reutiliza quatro navios para compor o cenário */
    place_ship_hv(board, 2, 2, 3, 1);
    place_ship_hv(board, 6, 5, 3, 0);
    place_ship_diag_main(board, 1, 7, 3);
    place_ship_diag_anti(board, 4, 4, 3);

    print_board(board, "=== Nível Mestre (antes das habilidades) ===");

    /* Habilidades 5x5 */
    const int A = 5;
    int cone[A][A], cross[A][A], oct[A][A];

    build_cone(A, cone);
    build_cross(A, cross);
    build_octahedron(A, oct);

    /* Define origens (centro das habilidades) no tabuleiro */
    int origin_cone_row = 1, origin_cone_col = 2;   /* topo esquerdo */
    int origin_cross_row = 5, origin_cross_col = 5; /* centro */
    int origin_oct_row = 8, origin_oct_col = 7;     /* parte inferior direita */

    /* Sobrepor habilidades (marca 5 onde 1 e não houver navio) */
    overlay_ability(board, A, cone, origin_cone_row, origin_cone_col);
    overlay_ability(board, A, cross, origin_cross_row, origin_cross_col);
    overlay_ability(board, A, oct, origin_oct_row, origin_oct_col);

    print_board(board, "=== Nível Mestre: Navios + Habilidades (Cone, Cruz, Octaedro) ===");
}

/* =======
   main()
   ======= */
int main(void) {
    printf("🛳️ Batalha Naval — Vetores e Matrizes (C)\n");

    nivel_novato();
    nivel_aventureiro();
    nivel_mestre();

    return 0;
}
