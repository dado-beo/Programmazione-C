#include <stdio.h>
#include <string.h>

#define DIM 10

// Prototipo della funzione (char* s equivale a char s[])
int rimozione(char* s);

int main(void) {
    char s[DIM] = "";

    printf("Inserisci una stringa: ");
    scanf("%s", &s[0]);                   // &s[0] equivale a s

    // Invocazione della funzione e controllo dei 3 casi richiesti
    if (rimozione(&s[0])) {
        if (*s == '\0')                   // *s == '\0' equivale a s[0] == '\0' (stringa vuota)
            printf("la stringa e' vuota\n");
        else
            printf("la stringa aggiornata e' %s\n", s);
    } else {
        printf("la stringa non e' stata aggiornata\n");
    }

    return 0;
}

int rimozione(char* s) {
    int i;
    int len = (int)strlen(s);
    int aggiornata = 0;

    if (len >= 2) {
        // Sposta a sinistra di 1 posizione i caratteri centrali (escludendo primo e ultimo)
        for (i = 0; i < len - 2; i++) {
            *(s + i) = *(s + i + 1);      // equivale a s[i] = s[i + 1]
        }

        // Chiude la nuova stringa tagliando via anche l'ultimo carattere
        *(s + len - 2) = '\0';            // equivale a s[len - 2] = '\0'
        aggiornata = 1;
    }

    return aggiornata;
}