#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define R 5
#define C 20

// Parametro: char m[][C] (equivale a char (*m)[C])
void caricaVS(char m[][C]) {
    for(int r = 0; r < R; r++) {
        printf("\nInserire la stringa alla riga %d (max %d caratteri, senza spazi): ", r, C - 1);
        scanf("19%s", m[r]);
    }
}

int contaStringhe(char m[][C]) {
    int contaValide = 0;
    int len;
    for(int r = 0; r < R; r++) {
        len = (int)strlen(m[r]);
        if (len > 0 && isupper((unsigned char)m[r][0]) && islower((unsigned char)m[r][len - 1])) {
            contaValide++;
        }
    }

    return contaValide;
}

int main (void) {
    char m[R][C] = {""};

    caricaVS(m);
    int n = contaStringhe(m); // conta il numero di stringhe che iniziano con una lettera maiuscola (isupper) e finiscono con una minuscola (islower)

    printf("Il numero di stringhe che iniziano con una lettera maiuscola e finiscono con una minuscola è di: %d\n", n);

    return 0;
}