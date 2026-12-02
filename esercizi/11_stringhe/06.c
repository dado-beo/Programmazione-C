#include <stdio.h> 
#include <string.h>

#define DIM 100

void sostituzione(char s1[], char s2[], char s3[]) {
    int i;
    // Primo ciclo copia i caratteri di s1 in s3
    for (i = 0; s1[i] != '\0'; i++) {
        s3[i] = s1[i];
    }

    //copia di seguito i caratteri di s2 in s3
    for (int a = 0; s2[a] != '\0'; a++) {
        s3[i] = s2[a];
        i++;
    }
    s3[i] = '\0';
}

int main (void) {
    char s1[DIM] = "";
    char s2[DIM] = "";
    char s3[DIM * 2] = "";

    printf("Inserisci la prima stringa: ");
    fgets(s1, DIM, stdin);
    s1[strcspn(s1, "\n")] = '\0';

    printf("Inserisci la seconda stringa: ");
    fgets(s2, DIM, stdin);
    s2[strcspn(s2, "\n")] = '\0';

    sostituzione(s1, s2, s3);

    // visualizza la terza stringa
    printf("La terza stringa è: %s", s3);

    return 0;
}