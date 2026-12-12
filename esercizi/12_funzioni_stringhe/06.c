#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DIM 100

void controlla_password(char s[]) {
    int valida;
    do {
        valida = 1;
        int len, almeno_1_maiusc = 0, almeno_1_minusc = 0, almeno_1_cifra = 0;

        printf("Inserisci la password: ");
        fgets(s, DIM, stdin);
        s[strcspn(s, "\n")] = '\0';

        len = (int)strlen(s);

        // Unico ciclo per verificare tutti e tre i requisiti
        for (int i = 0; s[i] != '\0'; i++) {
            unsigned char c = (unsigned char)s[i];
            if (isupper(c)) {
                almeno_1_maiusc = 1;
            } else if (islower(c)) {
                almeno_1_minusc = 1;
            } else if (isdigit(c)) {
                almeno_1_cifra = 1;
            }
        }

        if (len < 8 || !almeno_1_maiusc || !almeno_1_minusc || !almeno_1_cifra) {
            printf("ERRORE: la password non e' corretta!\n");
            valida = 0;
        }
    } while (!valida);
}

int main(void) {
    char s[DIM] = "";

    controlla_password(s);

    printf("Password inserita con successo!\n");
    return 0;
}