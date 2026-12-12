#include <stdio.h>

#define DIM 100

void controlla_orario(int *ora, int *minuti, int *secondi) {
    int valido;
    do {
        valido = 1;

        printf("Inserisci ora, minuti, secondi: ");
        scanf("%d %d %d", ora, minuti, secondi);

        if ((*ora < 0 || *ora > 23) || (*minuti < 0 || *minuti > 59) || (*secondi < 0 || *secondi > 59)) {
            printf("ERRORE: l'orario non ha il formato corretto\n");
            valido = 0;
        }
    } while (!valido);
}

void inserisci_in_stringa(char s[], int ora, int minuti, int secondi) {
    sprintf(s, "%02d:%02d:%02d", ora, minuti, secondi);
}

int main(void) {
    char s[DIM] = "";
    int ora, minuti, secondi;

    controlla_orario(&ora, &minuti, &secondi);
    inserisci_in_stringa(s, ora, minuti, secondi);

    printf("l'orario e' %s\n", s);

    return 0;
}