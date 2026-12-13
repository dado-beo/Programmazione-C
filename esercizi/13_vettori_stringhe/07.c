#include <stdio.h>
#include <string.h>

#define N 5        
#define MAX_LEN 50 

void caricaStringhe(char v[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++) {
        printf("Inserisci la stringa %d: ", i + 1);
        scanf("%49s", v[i]);
    }
}

// Funzione che verifica se le stringhe sono ordinate alfabeticamente
int sonoOrdinate(char v[][MAX_LEN], int n) {
    for (int i = 0; i < n - 1; i++) {
        // Se v[i] viene dopo v[i+1] in ordine alfabetico, strcmp restituisce > 0
        if (strcmp(v[i], v[i + 1]) > 0) {
            return 0; // Non sono ordinate
        }
    }
    return 1; // Sono tutte ordinate
}

int main() {
    char vettore[N][MAX_LEN];

    caricaStringhe(vettore, N);

    // funzione di controllo e stampa del risultato
    if (sonoOrdinate(vettore, N) == 1) {
        printf("le stringhe sono ordinate\n");
    } else {
        printf("le stringhe non sono ordinate\n");
    }

    return 0;
}