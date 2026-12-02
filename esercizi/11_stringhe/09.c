#include <stdio.h>
#include <string.h>

#define DIM 100

void cercaOccorrenze(char s[], char c, int *p1, int *p2) {
    // Inizializza entrambi a -1 (caso in cui il carattere sia assente)
    *p1 = -1;
    *p2 = -1;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == c) {
            // Se *p1 è ancora -1, questa è la prima volta che incontriamo c
            if (*p1 == -1) {
                *p1 = i;
            }
            // Aggiorna sempre *p2: alla fine del ciclo conterrà l'ultimo indice trovato
            *p2 = i;
        }
    }
}

int main(void) {
    char s[DIM] = "";
    char c;
    int p1, p2;

    // Input stringa
    printf("Inserisci una stringa: ");
    fgets(s, DIM, stdin);
    s[strcspn(s, "\n")] = '\0';

    // Input carattere (lo spazio prima di %c ignora eventuali invii residui)
    printf("Inserisci un carattere: ");
    scanf(" %c", &c);

    // Chiamata passando gli indirizzi di p1 e p2
    cercaOccorrenze(s, c, &p1, &p2);

    // Stampa dei tre casi richiesti
    if (p1 == -1) {
        printf("\nAssente\n");
    } else if (p1 == p2) {
        printf("\nUnica occorrenza di '%c' in posizione %d\n", c, p1);
    } else {
        printf("\nPrima occorrenza di '%c' in posizione %d, ultima occorrenza di '%c' in posizione %d\n", c, p1, c, p2);
    }

    return 0;
}