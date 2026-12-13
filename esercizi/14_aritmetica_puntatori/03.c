#include <stdio.h>

#define R 3
#define C 3

// Prototipi delle funzioni (int (*m)[C] equivale a int m[][C])
void carica_matrice(int (*m)[C]);
void visualizza_matrice(int (*m)[C]);

int main(void) {
    int mat[R][C];

    // Caricamento della matrice (&mat[0] equivale a mat)
    carica_matrice(&mat[0]);

    // Visualizzazione di indici e valori della matrice
    visualizza_matrice(&mat[0]);

    return 0;
}

void carica_matrice(int (*m)[C]) {
    int r, c;

    // 1. Inserimento da tastiera della sola prima riga (riga 0)
    for (c = 0; c < C; c++) {
        printf("Inserire il valore su riga 0 colonna %d: ", c);
        scanf("%d", *(m + 0) + c);       // *(m + 0) + c (o *m + c) equivale a &m[0][c]
    }

    // 2. Riempimento automatico delle righe successive (da r = 1 a R - 1)
    for (r = 1; r < R; r++) {
        for (c = 0; c < C; c++) {
            *(*(m + r) + c) = *(*(m + r - 1) + c) + 1; // equivale a m[r][c] = m[r - 1][c] + 1
        }
    }
}

void visualizza_matrice(int (*m)[C]) {
    int r, c;
    printf("\nMatrice (indici e valori):\n");
    for (r = 0; r < R; r++) {
        for (c = 0; c < C; c++) {
            printf("[%d][%d]: %d\t", r, c, *(*(m + r) + c)); // *(*(m + r) + c) equivale a m[r][c]
        }
        printf("\n");
    }
}