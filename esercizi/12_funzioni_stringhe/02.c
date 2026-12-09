#include <stdio.h>
#include <string.h>

#define DIM 100

int rimuoviCaratteri(char s[]) {
    size_t len = strlen(s);

    if (len >= 2) {
        // Sposta i caratteri da s[1] in poi a sinistra di una posizione
        // (len - 2 caratteri utili rimasti)
        memmove(s, s + 1, len - 2);
        
        // Posiziona il nuovo terminatore al posto dell'ultimo carattere
        s[len - 2] = '\0';
        
        return 1;
    }

    return 0;
}

int main(void) {
    char s[DIM] = "";

    printf("Inserisci una stringa: ");
    if (fgets(s, DIM, stdin) != NULL) {
        s[strcspn(s, "\n")] = '\0';

        int rimosso = rimuoviCaratteri(s);

        if (rimosso == 0) {
            printf("La stringa non e' stata aggiornata.\n");
        } else if (s[0] == '\0') {
            printf("La stringa e' vuota.\n");
        } else {
            printf("La stringa aggiornata e' %s\n", s);
        }
    }

    return 0;
}