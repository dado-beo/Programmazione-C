#include <stdio.h>
#include <string.h>

#define N 6       
#define MAX_LEN 50 

void caricaStringhe(char v[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++) {
        printf("Inserisci la stringa %d: ", i);
        scanf("%49s", v[i]);
    }
}

void visualizzaStringhe(char v[][MAX_LEN], int n) {
    printf("\nContenuto del vettore:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d]: \"%s\"\n", i, v[i]);
    }
}

// Copia le stringhe da v1 a v2 senza duplicati e completa con stringhe vuote
void copiaSenzaDuplicati(char v1[][MAX_LEN], char v2[][MAX_LEN], int n) {
    int countV2 = 0; // Indice per inserire le stringhe univoche in v2

    for (int i = 0; i < n; i++) {
        int duplicato = 0;

        // Controlla se v1[i] è già presente tra gli elementi inseriti in v2
        for (int j = 0; j < countV2; j++) {
            if (strcmp(v1[i], v2[j]) == 0) {
                duplicato = 1;
                break;
            }
        }

        // Se non è un duplicato, la copia in v2
        if (!duplicato) {
            strcpy(v2[countV2], v1[i]);
            countV2++;
        }
    }

    // Completa le posizioni rimanenti di v2 con stringhe vuote
    for (int i = countV2; i < n; i++) {
        strcpy(v2[i], ""); // Oppure v2[i][0] = '\0';
    }
}

int main() {
    char v1[N][MAX_LEN];
    char v2[N][MAX_LEN];

    caricaStringhe(v1, N);

    copiaSenzaDuplicati(v1, v2, N);

    visualizzaStringhe(v2, N);

    return 0;
}