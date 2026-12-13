#include <stdio.h>

#define DIM 5

// Prototipi delle funzioni (int* v equivale a int v[])
void carica_vettore(int* v);
int ordinato_crescente(int* v);

int main(void) {
    int vet[DIM];

    // Caricamento del vettore (&vet[0] equivale a vet)
    carica_vettore(&vet[0]);

    // Verifica dell'ordine crescente e stampa del risultato
    if (ordinato_crescente(&vet[0]))
        printf("il vettore e' ordinato\n");
    else
        printf("il vettore non e' ordinato\n");

    return 0;
}

void carica_vettore(int* v) {
    int i;
    for (i = 0; i < DIM; i++) {
        printf("Inserire il valore con indice %d: ", i);
        scanf("%d", v + i);              // v + i equivale a &v[i]
    }
}

int ordinato_crescente(int* v) {
    int i, ordinato = 1;
    for (i = 1; i < DIM && ordinato; i++) {
        if (*(v + i - 1) > *(v + i))     // equivale a if (v[i - 1] > v[i])
            ordinato = 0;
    }
    return ordinato;
}