#include <stdio.h>
#include <string.h>

#define DIM 100

int aggiungiAlCentro(char s[], char c) {
    size_t len = strlen(s);

    // Verifica che ci sia spazio per 1 nuovo carattere + il terminatore '\0'
    if (len + 1 < DIM) {
        size_t mid = len / 2;

        // Sposta a destra di 1 posizione la seconda metà (incluso '\0')
        memmove(s + mid + 1, s + mid, len - mid + 1);

        // Inserisce il carattere al centro
        s[mid] = c;

        return 1;
    }

    return 0;
}

int main(void) {
    char s[DIM] = "";
    char c;

    printf("Inserisci una stringa: ");
    if (fgets(s, DIM, stdin) != NULL) {
        s[strcspn(s, "\n")] = '\0';

        printf("Inserisci un carattere da aggiungere al centro: ");
        // Lo spazio prima di %c ignora eventuali '\n' rimasti nel buffer
        if (scanf(" %c", &c) == 1) {
            int aggiunto = aggiungiAlCentro(s, c);

            if (aggiunto == 1) {
                printf("La stringa aggiornata e': %s\n", s);
            } else {
                printf("La stringa non e' stata aggiornata (spazio insufficiente).\n");
            }
        }
    }

    return 0;
}