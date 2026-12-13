#include <stdio.h>
#include <string.h>

#define R 5
#define C 20
#define DIM 10

void caricaVS(char m[][C]) {
    for (int r = 0; r < R; r++) {
        printf("Inserisci la stringa alla riga %d (max %d caratteri, senza spazi): ", r, C - 1);
        scanf("%19s", m[r]);
    }
}

void visualizzaVS(const char m[][C]) {
    for (int r = 0; r < R; r++) {
        printf("%d: %s\t", r, m[r]);
    }
    printf("\n");
}

void ricercaParola(const char m[][C], const char parola[], int *p1, int *p2) {
    *p1 = -1;
    *p2 = -1;

    for (int r = 0; r < R; r++) {
        if (strcmp(m[r], parola) == 0) {
            if (*p1 == -1) {
                *p1 = r; // Prima occorrenza
            }
            *p2 = r;     // Ultima occorrenza trovata finora
        }
    }
}

int main(void) {
    char m[R][C] = {""};
    char parola[DIM];
    int p1, p2;

    caricaVS(m);
    visualizzaVS(m);

    printf("Inserisci una parola da cercare (max %d caratteri): ", DIM - 1);
    scanf("%9s", parola);

    ricercaParola(m, parola, &p1, &p2);

    if (p1 == -1) {
        printf("\"%s\" non e' presente.\n", parola);
    } else if (p1 == p2) {
        printf("L'unica occorrenza di \"%s\" ha indice %d.\n", parola, p1);
    } else {
        printf("La prima occorrenza di \"%s\" ha indice %d, l'ultima occorrenza di \"%s\" ha indice %d.\n",
               parola, p1, parola, p2);
    }

    return 0;
}