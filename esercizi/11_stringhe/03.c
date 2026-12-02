#include <stdio.h>
#include <string.h>

#define DIM 100

void caricaStringa(char s[]) {
    int errore;

    do {
        errore = 0;

        printf("Inserisci una stringa (solo lettere): ");
        fgets(s, DIM, stdin);
        s[strcspn(s, "\n")] = '\0';

        // Evita che una stringa vuota venga accettata
        if (strlen(s) == 0) {
            errore = 1;
        }

        for (int i = 0; s[i] != '\0'; i++) {
            if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))) {
                errore = 1;
                break; // Appena trovi un errore, inutile continuare il ciclo
            }
        }

        if (errore == 1) {
            printf("ERRORE: la stringa contiene caratteri non alfabetici.\n");
        }

    } while (errore != 0);
}

void sostituisciLettereAvanti(char s[], int k) {
    // Riporta k nell'intervallo [0, 25] anche se k > 26 o negativo
    k = ((k % 26) + 26) % 26;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = 'a' + (s[i] - 'a' + k) % 26;
        } else if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = 'A' + (s[i] - 'A' + k) % 26;
        }
    }
}

void sostituisciLettereIndietro(char s[], int k) {
    k = ((k % 26) + 26) % 26;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            // Il "+ 26" evita numeri negativi prima del modulo
            s[i] = 'a' + (s[i] - 'a' - k + 26) % 26;
        } else if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = 'A' + (s[i] - 'A' - k + 26) % 26;
        }
    }
}

int main(void) {
    char s[DIM] = "";
    int k;

    caricaStringa(s);

    printf("Inserisci la chiave intera k per cifrare: ");
    scanf("%d", &k);

    sostituisciLettereAvanti(s, k);
    printf("Stringa cifrata: %s\n", s);

    sostituisciLettereIndietro(s, k);
    printf("Stringa decifrata: %s\n", s);

    return 0;
}