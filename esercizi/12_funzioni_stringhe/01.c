#include <stdio.h>
#include <string.h>

#define DIM 100

int aggiungiPunti(char s[]) {
    size_t len = strlen(s);
    
    // Servono 2 caratteri per i punti + 1 per il terminatore '\0'
    if (len + 3 <= DIM) {
        // Sposta l'intera stringa (incluso '\0') a destra di 1 posizione
        memmove(s + 1, s, len + 1);
        
        // Inserisce il punto all'inizio
        s[0] = '.';
        
        // Aggiunge il punto alla fine
        strcat(s, ".");
        
        return 1;
    }
    return 0;
}

int main(void) {
    char s[DIM] = "";

    printf("Inserisci una stringa: ");
    if (fgets(s, DIM, stdin) != NULL) {
        s[strcspn(s, "\n")] = '\0';

        if (aggiungiPunti(s) == 1) {
            printf("La stringa aggiornata e': %s\n", s);
        } else {
            printf("La stringa non e' stata aggiornata (spazio insufficiente).\n");
        }
    }

    return 0;
}