#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DIM 100

int rimuovi_non_alfabetici(char s[]) {
    int j = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (isalpha((unsigned char)s[i])) {
            s[j] = s[i];
            j++;
        }
    }
    s[j] = '\0';

    if (j == 0) {
        return 1; // La stringa risultante e' vuota
    }
    return 0;
}

void formatta_stringa(char s[]) {
    if (s[0] == '\0') {
        return; // Sicurezza nel caso venga chiamata su stringa vuota
    }

    s[0] = (char)toupper((unsigned char)s[0]);

    for (int i = 1; s[i] != '\0'; i++) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
}

int main(void) {
    char s[DIM] = "";

    printf("Inserisci una stringa: ");
    fgets(s, DIM, stdin);
    s[strcspn(s, "\n")] = '\0';

    if (rimuovi_non_alfabetici(s) == 1) {
        printf("la stringa e' vuota\n");
    } else {
        formatta_stringa(s);
        printf("la stringa aggiornata e' %s\n", s);
    }

    return 0;
}