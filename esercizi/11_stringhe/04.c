#include <stdio.h>
#include <string.h>

#define DIM 100

void nomePersona(char s[]) {
    int errore;
    do {
        errore = 0;
        printf("Inserisci il nome di una persona composto da: \n- almeno 3 caratteri;\n- una lettera iniziale maiuscola;\n- le altre lettere minuscole;\n");
        fgets(s, DIM, stdin);
        s[strcspn(s, "\n")] = '\0';
        
        // almeno 3 caratteri
        if(strlen(s) < 3) {
            errore = 1;
        }

        // una lettera iniziale maiuscola
        if(!(s[0] >= 'A' && s[0] <= 'Z')) {
            errore = 1;
        }

        for (int i = 1; s[i] != '\0'; i++) {
            if(!(s[i] >= 'a' && s[i] <= 'z')) {
                errore = 1;
            }
        }

        if (errore == 1) {
            printf("ERRORE: il nome non e' corretto\n");
        }

    } while (errore != 0);
}

int main (void) {
    char s[DIM] = "";

    nomePersona(s);
    printf("Il nome è: %s", s);

    return 0;
}