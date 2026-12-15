#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define R 5
#define C 20

// Prototipi delle funzioni (char (*m)[C] equivale a char m[][C])
void carica_stringhe(char (*m)[C]);
int conta_maiuscola_minuscola(char (*m)[C]);

int main(void) {
    char vet[R][C];
    int conteggio;

    // Caricamento del vettore di stringhe (&vet[0] equivale a vet)
    carica_stringhe(&vet[0]);

    // Conteggio delle stringhe che iniziano con maiuscola e finiscono con minuscola
    conteggio = conta_maiuscola_minuscola(&vet[0]);

    // Stampa del risultato
    printf("%d stringhe iniziano con maiuscola e terminano con minuscola\n", conteggio);

    return 0;
}

void carica_stringhe(char (*m)[C]) {
    int r;
    for (r = 0; r < R; r++) {
        printf("Inserire la stringa con indice %d: ", r);
        scanf("%s", *(m + r));           // *(m + r) equivale a m[r] (indirizzo del 1° carattere, tipo char*)
    }
}

int conta_maiuscola_minuscola(char (*m)[C]) {
    int r, len, cont = 0;

    for (r = 0; r < R; r++) {
        len = (int)strlen(*(m + r));     // Calcola la lunghezza della stringa alla riga r

        if (len > 0) {
            // *(*(m + r) + 0) equivale a m[r][0] (primo carattere)
            // *(*(m + r) + len - 1) equivale a m[r][len - 1] (ultimo carattere prima di '\0')
            if (isupper((unsigned char)*(*(m + r) + 0)) &&
                islower((unsigned char)*(*(m + r) + len - 1))) {
                cont++;
            }
        }
    }

    return cont;
}