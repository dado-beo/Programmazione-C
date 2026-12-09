#include <stdio.h>
#include <string.h>

#define DIM 100

int rimuoviCarattereCentrale(char s[]) {
    size_t len = strlen(s);
    size_t mid = len / 2;

    if(mid % 2 != 0) {
        // Sposta a sinistra di 1 posizione la seconda metà (incluso '\0')
        memmove(s + mid, s + mid + 1, len - mid);

        return 1; // Se è stato rimosso
    }

    return 0; // Se non è stato rimosso
}

int main (void) {
    char s[DIM] = "";

    printf("Inserisci una stringa: ");
    fgets(s, DIM, stdin);
    s[strcspn(s, "\n")] = '\0';

    return 0;
}