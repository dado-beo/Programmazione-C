#include <stdio.h>
#include <string.h>

#define DIM 10

// Prototipo della funzione (char* s equivale a char s[])
int aggiungi_punti(char* s);

int main(void) {
    char str[DIM];

    printf("Inserisci una stringa: ");
    scanf("%s", &str[0]);                // &str[0] equivale a str

    // Invocazione della funzione e stampa del risultato
    if (aggiungi_punti(&str[0]))
        printf("la stringa aggiornata e' %s\n", str);
    else
        printf("la stringa non e' stata aggiornata\n");

    return 0;
}

int aggiungi_punti(char* s) {
    int i;
    int len = (int)strlen(s);
    int aggiornata = 0;

    // Servono 2 celle extra per i due punti più 1 cella per il terminatore '\0'
    if (len + 2 < DIM) {
        // Shift a destra di 1 posizione di tutti i caratteri per liberare la prima cella
        for (i = len; i > 0; i--) {
            *(s + i) = *(s + i - 1);     // equivale a s[i] = s[i - 1]
        }

        *s = '.';                        // equivale a s[0] = '.' (punto all'inizio)
        *(s + len + 1) = '.';            // equivale a s[len + 1] = '.' (punto alla fine)
        *(s + len + 2) = '\0';           // equivale a s[len + 2] = '\0' (nuovo tappo finale)

        aggiornata = 1;
    }

    return aggiornata;
}