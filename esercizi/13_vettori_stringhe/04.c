#include <stdio.h>
#include <string.h>

#define R 6
#define C 20

void caricaVS(char m[][C]) {
    printf("Inserisci la prima stringa (max %d caratteri, senza spazi): ", C - 1);
    scanf("%19s", m[0]);

    size_t len = strlen(m[0]);
    if (len == 0) return; // Sicurezza nel caso la stringa fosse vuota

    for (int r = 1; r < R; r++) {
        strcpy(m[r], m[r - 1]); // Copia la stringa precedente
        m[r][len - 1]++;        // Incrementa l'ultimo carattere (es. 'o' -> 'p' -> 'q'...)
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
    visualizzaVS(m);

    return 0;
}