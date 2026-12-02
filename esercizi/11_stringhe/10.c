#include <stdio.h>
#include <string.h>

#define DIM 100

int haDoppie(char s[]) {
    char precedente = '\0'; // All'inizio non c'è alcun carattere precedente

    for (int i = 0; s[i] != '\0'; i++) {
        // Verifica che s[i] sia una lettera dell'alfabeto
        int eLettera = (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z');

        // Se è una lettera ed è uguale al carattere del giro precedente, abbiamo una doppia
        if (eLettera && s[i] == precedente) {
            return 1;
        }

        // Salva il carattere attuale per confrontarlo al giro successivo
        precedente = s[i];
    }

    return 0;
}

int main(void) {
    char s[DIM] = "";

    printf("Inserisci una stringa: ");
    fgets(s, DIM, stdin);
    s[strcspn(s, "\n")] = '\0';

    if (haDoppie(s) == 1) {
        printf("\n\"%s\" contiene due lettere identiche consecutive.\n", s);
    } else {
        printf("\n\"%s\" non contiene due lettere identiche consecutive.\n", s);
    }

    return 0;
}