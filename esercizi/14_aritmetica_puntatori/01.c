#include <stdio.h>

#define DIM 5

// Prototipi delle funzioni (int* v equivale a int v[])
void carica_vettore(int* v);
int tutti_uguali(int* v);

int main(void) {
    int vet[DIM];

    // Caricamento del vettore (&vet[0] equivale a vet)
    carica_vettore(&vet[0]);

    // Verifica e stampa del risultato
    if (tutti_uguali(&vet[0]))
        printf("valori uguali\n");
    else
        printf("valori diversi\n");

    return 0;
}

void carica_vettore(int* v) {
    int i;
    for (i = 0; i < DIM; i++) {
        printf("Inserire il valore con indice %d: ", i);
        scanf("%d", v + i);              // v + i equivale a &v[i]
    }
}

int tutti_uguali(int* v) {
    int i, uguali = 1;
    // Confronto ogni elemento dal secondo in poi (i = 1) con il primo (*v)
    for (i = 1; i < DIM && uguali; i++) {
        if (*(v + i) != *v)              // equivale a if (v[i] != v[0])
            uguali = 0;
    }
    return uguali;
}