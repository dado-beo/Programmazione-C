#include <stdio.h>

#define R 3
#define C 3

// Prototipi delle funzioni (int (*m)[C] equivale a int m[][C])
void carica_matrice(int (*m)[C]);
int controlla_ordinamento(int (*m)[C]);

int main(void) {
    int mat[R][C];

    // 1. Invocazione funzione per caricare la matrice (&mat[0] equivale a mat)
    carica_matrice(&mat[0]);

    // 2. Controllo dell'ordinamento e visualizzazione del risultato
    if (controlla_ordinamento(&mat[0])) {
        printf("i valori sono ordinati\n");
    } else {
        printf("i valori non sono ordinati\n");
    }

    return 0;
}

// Funzione che carica la matrice inserendo i valori da tastiera
void carica_matrice(int (*m)[C]) {
    int r, c;
    for (r = 0; r < R; r++) {
        for (c = 0; c < C; c++) {
            printf("Inserire il valore su riga %d colonna %d: ", r, c);
            scanf("%d", *(m + r) + c);   // *(m + r) + c equivale a &m[r][c]
        }
    }
}

// Funzione che controlla se la matrice è ordinata in modo crescente riga per riga
// (scorrendo tutta la matrice in ordine lineare in memoria, ogni elemento deve essere >= al precedente)
int controlla_ordinamento(int (*m)[C]) {
    int r, c;
    int ordinata = 1;
    int prec;

    for (r = 0; r < R && ordinata; r++) {
        for (c = 0; c < C && ordinata; c++) {
            // Se siamo alla primissima cella [0][0], non c'è un precedente con cui confrontare
            if (r == 0 && c == 0) {
                prec = *(*(m + 0) + 0);  // equivale a m[0][0]
                continue;
            }

            // Valore corrente
            int corrente = *(*(m + r) + c); // equivale a m[r][c]

            // Se il precedente è strettamente maggiore del corrente, l'ordine è violato
            if (prec > corrente) {
                ordinata = 0;
            }

            // Aggiorna il valore precedente per il prossimo controllo
            prec = corrente;
        }
    }

    return ordinata;
}