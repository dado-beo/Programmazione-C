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

void convertiMinuscole(char m[][C]) {
    for (int r = 0; r < R; r++) {
        for (int c = 0; m[r][c] != '\0'; c++) {
            unsigned char ch = (unsigned char)m[r][c];
            if (isupper(ch)) {
                m[r][c] = (char)tolower(ch);
            }
        }
    }
}

void visualizzaVS(const char m[][C]) {
    for (int r = 0; r < R; r++) {
        printf("%d: %s\t", r, m[r]);
    }
    printf("\n");
}

int main(void) {
    char m[R][C] = {""};

    caricaVS(m);
    convertiMinuscole(m);
    visualizzaVS(m);

    return 0;
}