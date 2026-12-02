#include <stdio.h> 
#include <string.h>

#define DIM 100

void sostituzione(char s1[], char s2[], char s3[]) {
    int i, a;
    int meta = strlen(s1) / 2;

    // Copia la prima metà di s1 in s2
    for (i = 0; i < meta; i++) {
        s2[i] = s1[i];
    }
    s2[i] = '\0'; // Chiude correttamente la stringa s2

    // Copia la seconda metà di s1 in s3
    for (a = 0; s1[i] != '\0'; a++, i++) {
        s3[a] = s1[i];
    }
    s3[a] = '\0'; // Chiude correttamente la stringa s3
}

int main(void) {
    char s1[DIM] = "";
    char s2[DIM] = "";
    char s3[DIM] = "";

    printf("Inserisci la prima stringa: ");
    fgets(s1, DIM, stdin);
    s1[strcspn(s1, "\n")] = '\0';

    sostituzione(s1, s2, s3);

    printf("\nLa seconda stringa è: %s", s2);
    printf("\nLa terza stringa è: %s\n", s3);

    return 0;
}