#include <stdio.h>
#include <string.h>

#define DIM 100

int cerca_carattere(const char s[], char c) {
    char *prima = strchr(s, c);
    char *ultima = strrchr(s, c);

    if (prima == NULL) {
        return 0;
    } else if (prima == ultima) {
        return 1;
    } else {
        return 2;
    }
}

int main(void) {
    char s[DIM] = "";
    char c;
    int risultato;

    printf("Inserisci una stringa: ");
    fgets(s, DIM, stdin);
    s[strcspn(s, "\n")] = '\0';

    printf("Inserisci un carattere da cercare: ");
    scanf(" %c", &c);

    risultato = cerca_carattere(s, c);

    if (risultato == 0) {
        printf("'%c' non e' presente in \"%s\"\n", c, s);
    } else if (risultato == 1) {
        printf("'%c' e' presente una sola volta in \"%s\"\n", c, s);
    } else {
        printf("'%c' e' presente almeno due volte in \"%s\"\n", c, s);
    }

    return 0;
}