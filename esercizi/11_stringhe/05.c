#include <stdio.h>
#include <string.h>

#define DIM 100

void caricaPassword(char s[]) {
    int errore;

    do {
        errore = 0;

        printf("Inserisci una password che deve contenere:\n"
               "- almeno 8 caratteri\n"
               "- almeno una lettera maiuscola\n"
               "- almeno una lettera minuscola\n"
               "- almeno una cifra\n"
               "- almeno un simbolo di punteggiatura (. , ; : ? !)\n"
               "- almeno un carattere speciale (@ # * $ %%)\n"
               "Password: ");

        fgets(s, DIM, stdin);
        s[strcspn(s, "\n")] = '\0'; // Doppi apici "\n"

        // 1. Controllo lunghezza
        if (strlen(s) < 8) {
            errore = 1;
        }

        // Contatori per i 5 requisiti sui caratteri
        int maiuscole = 0;
        int minuscole = 0;
        int cifre = 0;
        int punteggiatura = 0;
        int speciali = 0;

        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') {
                maiuscole++;
            } else if (s[i] >= 'a' && s[i] <= 'z') {
                minuscole++;
            } else if (s[i] >= '0' && s[i] <= '9') {
                cifre++;
            } else if (s[i] == '.' || s[i] == ',' || s[i] == ';' ||
                       s[i] == ':' || s[i] == '?' || s[i] == '!') {
                punteggiatura++;
            } else if (s[i] == '@' || s[i] == '#' || s[i] == '*' ||
                       s[i] == '$' || s[i] == '%') {
                speciali++;
            }
        }

        // Verifica che ogni requisito sia presente almeno 1 volta
        if (maiuscole == 0 || minuscole == 0 || cifre == 0 ||
            punteggiatura == 0 || speciali == 0) {
            errore = 1;
        }

        if (errore == 1) { // Doppio uguale ==
            printf("\nERRORE: la password non e' corretta\n\n");
        }

    } while (errore != 0);
}

void confermaPassword(char passwordOriginale[]) {
    char conferma[DIM];
    int uguale;

    do {
        uguale = 1;

        printf("Conferma la password: ");
        fgets(conferma, DIM, stdin);
        conferma[strcspn(conferma, "\n")] = '\0';

        // strcmp restituisce 0 se le due stringhe sono identiche
        if (strcmp(passwordOriginale, conferma) != 0) {
            uguale = 0;
            printf("ERRORE: la password non corrisponde\n\n");
        }

    } while (uguale == 0);
}

int main(void) {
    char password[DIM] = "";

    caricaPassword(password);
    printf("\nPassword valida!\n\n");

    confermaPassword(password);
    printf("\nPassword confermata con successo!\n");

    return 0;
}