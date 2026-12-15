#include <stdio.h>
#include <string.h>

#define R 6
#define C 20

// Prototipi delle funzioni (char (*m)[C] equivale a char m[][C])
void carica_vettore(char (*m)[C]);
void visualizza_vettore(char (*m)[C]);

int main(void) {
    char vet[R][C];

    // Caricamento del vettore di stringhe (&vet[0] equivale a vet)
    carica_vettore(&vet[0]);

    // Visualizzazione di indici e stringhe
    visualizza_vettore(&vet[0]);

    return 0;
}

void carica_vettore(char (*m)[C]) {
    int r, len;

    // 1. Inserimento da tastiera della sola prima stringa (riga 0)
    printf("Inserire la prima stringa: ");
    scanf("%s", *(m + 0));               // *(m + 0) (o *m) equivale a m[0]

    len = (int)strlen(*(m + 0));         // Lunghezza della stringa inserita

    // 2. Caricamento automatico delle righe successive (da r = 1 a R - 1)
    for (r = 1; r < R; r++) {
        // Copia la stringa precedente nella riga corrente
        strcpy(*(m + r), *(m + r - 1));  // equivale a strcpy(m[r], m[r - 1])

        // Incrementa di 1 (codice ASCII) l'ultimo carattere della stringa
        if (len > 0) {
            *(*(m + r) + len - 1) = *(*(m + r - 1) + len - 1) + 1; // equivale a m[r][len - 1] = m[r - 1][len - 1] + 1
        }
    }
}

void visualizza_vettore(char (*m)[C]) {
    int r;
    printf("\nVettore di stringhe:\n");
    for (r = 0; r < R; r++) {
        printf("%d: %s\t", r, *(m + r));   // *(m + r) equivale a m[r]
    }
    printf("\n");
}