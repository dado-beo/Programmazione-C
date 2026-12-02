#include <stdio.h>
#include <string.h>

#define DIM 100

int presenteInStringa(char s1[], char c) {
    for (int i = 0; s1[i] != '\0'; i++) {
        if (s1[i] == c) {
            return 1; // Presente
        }
    }
    return 0; // Non presente
}

void copiaCaratteriNoRipetizioni(char s1[], char s2[]) {
    int k = 0;
    s2[0] = '\0'; // Inizializza s2 come stringa vuota

    for (int i = 0; s1[i] != '\0'; i++) {
        if (presenteInStringa(s2, s1[i]) == 0) {
            s2[k] = s1[i];
            k++;
            s2[k] = '\0'; // Mantiene s2 sempre valida come stringa
        }
    }
}

int main(void) {
    char s1[DIM] = "";
    char s2[DIM] = "";
    char c;

    // Input
    printf("Inserisci la prima stringa: ");
    fgets(s1, DIM, stdin);
    s1[strcspn(s1, "\n")] = '\0';

    printf("Inserisci un carattere da ricercare: ");
    scanf(" %c", &c); // %c (con spazio davanti) invece di %s

    // Ricerca carattere
    int presente = presenteInStringa(s1, c);
    if (presente == 1) {
        printf("\n'%c' è presente nella stringa 1.\n", c); // %c invece di %s
    } else {
        printf("\n'%c' non è presente nella stringa 1.\n", c);
    }

    // Copia in s2 senza ripetizioni e stampa
    copiaCaratteriNoRipetizioni(s1, s2);
    printf("Stringa senza ripetizioni: %s\n", s2);

    return 0;
}