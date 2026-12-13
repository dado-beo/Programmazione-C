#include <stdio.h>
#include <string.h>

#define R 5
#define C 20

void riempiVS(char m[][C]) {
    for (int r = 0; r < R; r++) {
        printf("Inserisci la stringa alla riga %d (max %d caratteri, senza spazi): ", r, C - 1);
        scanf("%19s", m[r]);
    }
}

int maxLunghezza(const char m[][C]) {
    int lenMax = 0;
    for (int r = 0; r < R; r++) {
        int len = (int)strlen(m[r]);
        if (len > lenMax) {
            lenMax = len;
        }
    }
    return lenMax;
}

int main(void) {
    char m[R][C] = {""};

    riempiVS(m);
    int max = maxLunghezza(m);

    printf("La lunghezza massima è: %d\n", max);

    return 0;
}