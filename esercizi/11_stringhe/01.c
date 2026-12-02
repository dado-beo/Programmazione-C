#include <stdio.h>
#include <string.h>

#define DIM 100

void conteggioLettereMinuscole(char s[]) {
    printf("\nConteggio lettere minuscole\n");
    for (char c = 'a'; c <= 'z'; c++) {
        int count = 0;
        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] == c) {
                count++;
            }
        }
        printf("%c: %d\n", c, count);
    }
}

void conteggioLettereMaiuscole(char s[]) {
    printf("\nConteggio lettere maiuscole\n");
    for (char c = 'A'; c <= 'Z'; c++) {
        int count = 0;
        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] == c) {
                count++;
            }
        }
        printf("%c: %d\n", c, count);
    }
}

void conteggioCifre(char s[]) {
    printf("\nConteggio cifre\n");
    for (char c = '0'; c <= '9'; c++) {
        int count = 0;
        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] == c) {
                count++;
            }
        }
        printf("%c: %d\n", c, count);
    }
}

int main(void) {
    char s[DIM];

    printf("Inserisci una stringa (max %d caratteri): ", DIM - 1);
    fgets(s, DIM, stdin);
    
    // Rimuove l'eventuale carattere '\n' inserito da fgets
    s[strcspn(s, "\n")] = '\0';

    conteggioLettereMinuscole(s);
    conteggioLettereMaiuscole(s);
    conteggioCifre(s);

    return 0;
}