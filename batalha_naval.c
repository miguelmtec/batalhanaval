#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/*
 * Batalha Naval — Tema 5 (Nível Mestre)
 * Habilidades Especiais e Áreas de Efeito
 *
 * - Tabuleiro 10x10 (0 = água, 3 = navio, 5 = área afetada)
 * - Matrizes de habilidade (5x5) geradas dinamicamente com condicionais:
 *      * Cone   (aponta para baixo — origem no topo da matriz)
 *      * Cruz   (origem no centro)
 *      * Octaedro (losango — origem no centro)
 * - Sobreposição centrada no ponto de origem (linha,coluna) no tabuleiro
 * - Limites são checados ao aplicar a habilidade no tabuleiro
 * - Saídas claras usando printf e loops aninhados
 */

/* -------------------- Parâmetros -------------------- */
#define N 10          // tamanho do tabuleiro
#define H 5           // tamanho das matrizes de habilidade (ímpar)

/* Pontos de origem (linha, coluna) para cada habilidade no tabuleiro (0..N-1) */
const int ORIGEM_CONE_L = 2, ORIGEM_CONE_C = 2;
const int ORIGEM_CRUZ_L = 5, ORIGEM_CRUZ_C = 5;
const int ORIGEM_OCTA_L = 7, ORIGEM_OCTA_C = 3;

/* -------------------- Utilidades -------------------- */
void zera(int m[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m[i][j] = 0;
}

void exibe_tabuleiro(int t[N][N]) {
    puts("Legenda: 0=Agua  3=Navio  5=Area da habilidade\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", t[i][j]);
        }
        putchar('\n');
    }
    putchar('\n');
}

/* Posiciona alguns navios simples (exemplo) */
void posiciona_navios(int t[N][N]) {
    // Navio horizontal de tamanho 3
    for (int j = 4; j <= 6; j++) t[1][j] = 3;
    // Navio vertical de tamanho 3
    for (int i = 5; i <= 7; i++) t[i][7] = 3;
    // Navio diagonal principal de tamanho 5
    for (int k = 0; k < 5; k++) t[3+k][k] = 3;
}

/* -------------------- Habilidades (5x5) -------------------- */
/* As matrizes usam 0 e 1: 1 indica que a posição é afetada. */

/* Cone apontando para baixo. Centro na coluna do meio, vértice no topo.
 * Regra: na linha r, as colunas afetadas são centro-r .. centro+r
 * (r = 0..H-1).
 */
void matriz_cone(int h[H][H]) {
    int centro = H / 2;
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < H; c++) {
            int alcance = r; // cresce a cada linha (abre o cone)
            h[r][c] = (c >= centro - alcance && c <= centro + alcance) ? 1 : 0;
        }
    }
}

/* Cruz com origem no centro (linha == centro || coluna == centro) */
void matriz_cruz(int h[H][H]) {
    int centro = H / 2;
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < H; c++) {
            h[r][c] = (r == centro || c == centro) ? 1 : 0;
        }
    }
}

/* Octaedro (losango) com origem no centro: |r-centro| + |c-centro| <= raio */
void matriz_octaedro(int h[H][H]) {
    int centro = H / 2;
    int raio = centro; // para H=5, raio=2
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < H; c++) {
            int manhattan = (r > centro ? r - centro : centro - r)
                          + (c > centro ? c - centro : centro - c);
            h[r][c] = (manhattan <= raio) ? 1 : 0;
        }
    }
}

/* -------------------- Sobreposição no tabuleiro -------------------- */
/* Aplica a matriz de habilidade 5x5 no tabuleiro 10x10, centralizando no ponto (origL, origC).
 * Se a posição do tabuleiro já contém navio (3), mantemos 3; caso contrário, marcamos 5.
 * Checagem de limites impede acesso fora do tabuleiro.
 */
void aplica_habilidade(int tab[N][N], int hab[H][H], int origL, int origC) {
    int centro = H / 2;
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < H; c++) {
            if (hab[r][c] != 1) continue; // só aplica onde a habilidade tem 1

            int tr = origL + (r - centro); // traduz linha r da habilidade para o tabuleiro
            int tc = origC + (c - centro); // traduz coluna c da habilidade para o tabuleiro

            if (tr < 0 || tr >= N || tc < 0 || tc >= N) continue; // fora do tabuleiro

            if (tab[tr][tc] != 3)  // não sobrescreve navio
                tab[tr][tc] = 5;   // marca como área afetada
        }
    }
}

/* -------------------- Execução -------------------- */
int main(void) {
    int tabuleiro[N][N];
    zera(tabuleiro);
    posiciona_navios(tabuleiro);

    printf("=== Batalha Naval — Tema 5 (Habilidades Especiais) ===\n\n");

    puts("Tabuleiro inicial (com navios):");
    exibe_tabuleiro(tabuleiro);

    int cone[H][H], cruz[H][H], octa[H][H];
    matriz_cone(cone);
    matriz_cruz(cruz);
    matriz_octaedro(octa);

    // Aplica as habilidades
    aplica_habilidade(tabuleiro, cone, ORIGEM_CONE_L, ORIGEM_CONE_C);
    aplica_habilidade(tabuleiro, cruz, ORIGEM_CRUZ_L, ORIGEM_CRUZ_C);
    aplica_habilidade(tabuleiro, octa, ORIGEM_OCTA_L, ORIGEM_OCTA_C);

    puts("Tabuleiro apos habilidades (0=Agua, 3=Navio, 5=Area afetada):");
    exibe_tabuleiro(tabuleiro);

    puts("Habilidade (cone 5x5):");
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < H; j++) printf("%d ", cone[i][j]);
        putchar('\n');
    }
    putchar('\n');

    puts("Habilidade (cruz 5x5):");
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < H; j++) printf("%d ", cruz[i][j]);
        putchar('\n');
    }
    putchar('\n');

    puts("Habilidade (octaedro 5x5):");
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < H; j++) printf("%d ", octa[i][j]);
        putchar('\n');
    }
    putchar('\n');

    return 0;
}
