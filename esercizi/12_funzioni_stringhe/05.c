#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DIM 100

void inserisciNome(char nome[]) {
    int valido;

    do {
        valido = 1;

        printf("Inserisci un nome di persona: ");
        if (fgets(nome, DIM, stdin) == NULL) {
            nome[0] = '\0';
            return;
        }
        nome[strcspn(nome, "\n")] = '\0';

        size_t len = strlen(nome);

        // 1. Almeno 3 caratteri e prima lettera maiuscola
        if (len < 3 || !isupper((unsigned char)nome[0])) {
            valido = 0;
        } else {
            // 2. Tutte le altre lettere devono essere minuscole
            for (size_t i = 1; i < len; i++) {
                if (!islower((unsigned char)nome[i])) {
                    valido = 0;
                    break;
                }
            }
        }

        if (!valido) {
            printf("ERRORE: il nome non e' corretto\n");
        }
    } while (!valido);
}

int main(void) {
    char nome[DIM] = "";

    inserisciNome(nome);
    printf("il nome e' %s\n", nome);

    return 0;
}