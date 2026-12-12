#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DIM 15

int raddoppia_cifre(int x) {
    char s[DIM];
    char nuova[DIM];
    int len, nuova_len, j = 0, risultato = 0;

    // 1. Converte l'intero x in stringa
    sprintf(s, "%d", x);
    len = (int)strlen(s);

    // 2. Calcola la lunghezza che avra' la stringa con le cifre raddoppiate
    if (s[0] == '-') {
        nuova_len = 1 + 2 * (len - 1); // Il segno '-' non si raddoppia
    } else {
        nuova_len = 2 * len;
    }

    // 3. Controlla se la dimensione del vettore lo consente (+1 per '\0')
    if (nuova_len >= DIM) {
        return 0;
    }

    // 4. Costruisce la nuova stringa raddoppiando solo le cifre
    for (int i = 0; s[i] != '\0'; i++) {
        if (isdigit((unsigned char)s[i])) {
            nuova[j++] = s[i];
            nuova[j++] = s[i];
        } else {
            nuova[j++] = s[i]; // Copia il segno '-' una sola volta
        }
    }
    nuova[j] = '\0';

    // 5. Riconverte la stringa in intero
    sscanf(nuova, "%d", &risultato);

    return risultato;
}

int main(void) {
    int x, aggiornato;

    printf("Inserisci un numero intero: ");
    scanf("%d", &x);

    aggiornato = raddoppia_cifre(x);

    if (aggiornato == 0) {
        printf("il numero non e' stato aggiornato\n");
    } else {
        printf("il numero aggiornato e' %d\n", aggiornato);
    }

    return 0;
}