#include <stdio.h>
#include <ctype.h>

#define R 5
#define C 20

void caricaVS(char m[][C]) {
    for (int r = 0; r < R; r++) {
        printf("Inserisci la stringa alla riga %d (max %d caratteri, senza spazi): ", r, C - 1);
        scanf("%19s", m[r]);
    }
}

void contaLettere(const char m[][C], int *p1, int *p2) {
    *p1 = 0; // Contatore maiuscole
    *p2 = 0; // Contatore minuscole

    for (int r = 0; r < R; r++) {
        for (int c = 0; m[r][c] != '\0'; c++) {
            unsigned char ch = (unsigned char)m[r][c];
            if (isupper(ch)) {
                (*p1)++;
            } else if (islower(ch)) {
                (*p2)++;
            }
        }
    }
}

int main(void) {
    char m[R][C] = {""};
    int maiuscole, minuscole;

    caricaVS(m);
    contaLettere(m, &maiuscole, &minuscole);

    printf("Il vettore contiene %d maiuscole e %d minuscole.\n", maiuscole, minuscole);

    return 0;
}