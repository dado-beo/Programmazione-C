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

int soloMinuscole(const char m[][C]) {
    for (int r = 0; r < R; r++) {
        for (int c = 0; m[r][c] != '\0'; c++) {
            if (!islower((unsigned char)m[r][c])) {
                return 0; // Appena trova un carattere non minuscolo, esce subito
            }
        }
    }
    return 1; // Tutti i caratteri controllati sono minuscoli
}

int main(void) {
    char m[R][C] = {""};

    caricaVS(m);

    if (soloMinuscole(m)) {
        printf("contiene solo minuscole\n");
    } else {
        printf("non contiene solo minuscole\n");
    }

    return 0;
}