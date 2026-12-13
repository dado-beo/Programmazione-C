#include <stdio.h>
#include <string.h>

#define R 3
#define C 20

void caricaVS(char m[][C]) {
    for (int r = 0; r < R; r++) {
        printf("Inserisci la stringa alla riga %d (max %d caratteri, senza spazi): ", r, C - 1);
        scanf("%19s", m[r]);
    }
}

void concatenaVS(const char m[][C], char s[]) {
    s[0] = '\0'; // Fondamentale: imposta s come stringa vuota prima di usare strcat

    for (int r = 0; r < R; r++) {
        strcat(s, m[r]);
    }
}

int main(void) {
    char m[R][C] = {""};
    char s[R * C]; // Capienza garantita per contenere tutte le stringhe di m

    caricaVS(m);
    concatenaVS(m, s);

    printf("La stringa concatenata e': %s\n", s);

    return 0;
}