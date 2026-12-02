#include <stdio.h>
#include <string.h>

#define DIM 100

void vocali_minuscole_maiuscole(char s[], int *p1, int *p2) {
    *p1 = 0;
    *p2 = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == 'a' || s[i] == 'e' || s[i] == 'i' || s[i] == 'o' || s[i] == 'u') {
            (*p1)++;
        } else if (s[i] == 'A' || s[i] == 'E' || s[i] == 'I' || s[i] == 'O' || s[i] == 'U') {
            (*p2)++;
        }
    }
}

void consonanti_minuscole_maiuscole(char s[], int *p1, int *p2) {
    *p1 = 0;
    *p2 = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        // Controlla se è una lettera minuscola e NON è una vocale
        if (s[i] >= 'a' && s[i] <= 'z') {
            if (s[i] != 'a' && s[i] != 'e' && s[i] != 'i' && s[i] != 'o' && s[i] != 'u') {
                (*p1)++;
            }
        }
        // Controlla se è una lettera maiuscola e NON è una vocale
        else if (s[i] >= 'A' && s[i] <= 'Z') {
            if (s[i] != 'A' && s[i] != 'E' && s[i] != 'I' && s[i] != 'O' && s[i] != 'U') {
                (*p2)++;
            }
        }
    }
}

int main(void) {
    char s[DIM] = "";
    int p1, p2;

    printf("Inserisci una stringa: ");
    fgets(s, DIM, stdin);
    s[strcspn(s, "\n")] = '\0';

    // Invocazione per le vocali (si passa l'indirizzo con &)
    vocali_minuscole_maiuscole(s, &p1, &p2);
    printf("%d vocali minuscole e %d vocali maiuscole\n", p1, p2);

    // Invocazione per le consonanti (possiamo riutilizzare p1 e p2)
    consonanti_minuscole_maiuscole(s, &p1, &p2);
    printf("%d consonanti minuscole e %d consonanti maiuscole\n", p1, p2);

    return 0;
}