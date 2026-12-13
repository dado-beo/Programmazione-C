/*
- =====================================================================================
- NOME FILE: 14_aritmetica_puntatori.c
- CORSO: Programmazione C (UPO)
- ARGOMENTO: Puntatori, Indirizzi di memoria, Aritmetica dei puntatori su Vettori,
-            Stringhe, Matrici e Vettori di Stringhe
- =====================================================================================
*
- --- NOTE SULLA TEORIA (Tratte dalle slide) ---
- 1. PUNTATORI E OPERATORI FONDAMENTALI:
-    - Un puntatore è una variabile che contiene l'indirizzo di memoria di un altro oggetto.
-    - Operatore '&' (indirizzo):  oggetto   ---> indirizzo (restituisce l'indirizzo del 1° byte).
-    - Operatore '*' (valore):     indirizzo ---> valore    (accede al dato puntato).
-
- 2. ARITMETICA DEI PUNTATORI, OFFSET E UNITÀ DI STORAGE:
-    - Sommare un intero 'i' (detto OFFSET o scostamento) a un puntatore 'p' NON aggiunge 'i' byte,
-      ma 'i' UNITÀ DI STORAGE, cioè: i * sizeof(tipo_puntato) byte.
-      * char*  -> p + i avanza di i * 1 byte
-      * int*   -> p + i avanza di i * 4 byte (su architetture a 32/64 bit standard)
-
- 3. VETTORI E STRINGHE (1D) - TABELLA DEI SINONIMI:
-    - Il nome del vettore 'v' (o della stringa 's') è il puntatore al primo elemento (&v[0]).
-    - In C i vettori sono sempre passati per riferimento (puntatore): 'int v[]' equivale a 'int* v'.
-    - Sinonimi Indirizzi:  v + i    <==>  &v[i]   (in particolare: v  <==> &v[0])
-    - Sinonimi Valori:    *(v + i)  <==>   v[i]   (in particolare: *v <==>  v[0])
-
- 4. MATRICI E VETTORI DI STRINGHE (2D) - MEMORIA E SINONIMI:
-    - In RAM una matrice è memorizzata RIGA PER RIGA (prima tutta la riga 0, poi la 1, ecc.).
-    - 'm' è il puntatore alla prima riga (&m[0]) ed è di tipo: int (*)[C] (puntatore a riga di C elementi).
-    - PERCHÉ SERVE 'C' NEI PARAMETRI int m[][C] O int (*m)[C]?
-      Per calcolare lo spiazzamento di riga (r * C * sizeof(tipo)) e sapere dove finisce una riga
-      e ne inizia un'altra nella memoria lineare.
-    - Sinonimi Indirizzo Riga (tipo int (*)[C]):   m + r          <==>  &m[r]
-    - Sinonimi Indirizzo 1° elem. riga (tipo int*): *(m + r)       <==>   m[r]  <==>  &m[r][0]
-    - Sinonimi Valore 1° elem. riga (tipo int):    *(*(m + r))     <==>   m[r][0]
-    - Sinonimi Indirizzo elemento [r][c] (int*):    *(m + r) + c   <==>  &m[r][c]
-    - Sinonimi Valore elemento [r][c] (int):       *(*(m + r) + c) <==>   m[r][c]
-    - Per un vettore di stringhe 'char m[R][C]', valgono gli stessi sinonimi:
-      *(m + r) è la stringa r-esima (char*), mentre *(*(m + r) + c) è il singolo carattere (char).
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// COSTANTI SIMBOLICHE
#define DIM 5       // Dimensione dei vettori di interi
#define R 2         // Numero di righe delle matrici di interi
#define C 3         // Numero di colonne delle matrici di interi
#define NUM_STR 5   // Numero di stringhe nel vettore di stringhe
#define LEN_STR 20  // Lunghezza massima (colonne) di ciascuna stringa

// =========================================================================
// PROTOTIPI DELLE FUNZIONI (Uso esplicito dell'aritmetica dei puntatori)
// =========================================================================

// --- Vettori di interi ---
void carica_vettore(int* v);                            // int* v equivale a int v[]
void visualizza_vettore(int* v);
void copia_vettore(int* v, int* w);
int confronta_vettori(int* v, int* w);
void ordina_vettore(int* v);
void shift_sinistra_circolare(int* v);
void shift_destra_circolare(int* v);

// --- Stringhe ---
int tutti_minuscoli(char* s);                           // char* s equivale a char s[]
int palindroma(char* s);

// --- Matrici di interi ---
void carica_matrice(int (*m)[C]);                       // int (*m)[C] equivale a int m[][C]
void visualizza_matrice(int (*m)[C]);
void copia_matrice(int (*m)[C], int (*w)[C]);
int confronta_matrici(int (*m)[C], int (*w)[C]);
int massimo_riga(int (*m)[C], int r);
int massimo_colonna(int (*m)[C], int c);

// --- Vettori di stringhe (Matrici di caratteri) ---
void carica_vettore_stringhe(char (*m)[LEN_STR]);       // char (*m)[C] equivale a char m[][C]
void visualizza_vettore_stringhe(char (*m)[LEN_STR]);
int tutte_consonanti(char (*m)[LEN_STR]);
int esiste_consonante(char (*m)[LEN_STR]);
int ordine_stringhe(char (*m)[LEN_STR]);
void ordina_vettore_stringhe(char (*m)[LEN_STR]);


int main(void) {

    // =========================================================================
    // 1. PUNTATORE A VARIABILE E INDIRIZZI DI MEMORIA (& e *)
    // =========================================================================
    printf("=== 1. PUNTATORE A VARIABILE E INDIRIZZI DI MEMORIA ===\n");

    int x = 12;     // Dichiarazione e assegnamento di una variabile intera (occupa 4 byte)
    int* p;         // Dichiarazione di un puntatore a intero
    p = &x;         // Assegnamento del puntatore: p contiene l'indirizzo del 1° byte di x

    printf("Valore di x: %d\n", x);
    printf("Indirizzo di x (&x): %p\n", (void*)&x);
    printf("Valore contenuto in p (indirizzo di x): %p\n", (void*)p);
    printf("Valore puntato da p (*p): %d\n", *p);
    printf("Indirizzo del puntatore p stesso (&p): %p\n\n", (void*)&p);


    // =========================================================================
    // 2. PUNTATORE A VETTORE, UNITÀ DI STORAGE E SINONIMI (1D)
    // =========================================================================
    printf("=== 2. PUNTATORE A VETTORE, OFFSET E SINONIMI ===\n");

    int v[DIM] = {10, 20, 30, 40, 50};
    int i;

    // 'v' equivale a '&v[0]' (tipo int*).
    // Incrementare v di 'i' (offset) sposta l'indirizzo di i * sizeof(int) byte (es. i * 4 byte).
    printf("Dimensione unità di storage per int: %lu byte\n", (unsigned long)sizeof(int));
    for (i = 0; i < DIM; i++) {
        printf("Indice %d -> Indirizzo (v+%d): %p [sinonimo &v[%d]: %p] | Valore *(v+%d): %d [sinonimo v[%d]: %d]\n",
               i, i, (void*)(v + i), i, (void*)&v[i], i, *(v + i), i, v[i]);
    }
    printf("\n");


    // =========================================================================
    // 3. FUNZIONI CON ARITMETICA ESPLICITA SUI VETTORI
    // =========================================================================
    printf("=== 3. OPERAZIONI SU VETTORI CON ARITMETICA ESPLICITA ===\n");

    int vet[DIM] = {40, 10, 50, 20, 30};
    int vet_copia[DIM];

    printf("Vettore originale:        ");
    visualizza_vettore(&vet[0]); // &vet[0] equivale a vet

    // Copia e confronto
    copia_vettore(vet, vet_copia);
    printf("Vettore copiato:          ");
    visualizza_vettore(vet_copia);
    printf("I due vettori sono uguali? %s\n", confronta_vettori(vet, vet_copia) ? "SI (1)" : "NO (0)");

    // Shift circolare a sinistra e a destra
    shift_sinistra_circolare(vet);
    printf("Dopo shift a sinistra:    ");
    visualizza_vettore(vet);

    shift_destra_circolare(vet);
    printf("Dopo shift a destra:      ");
    visualizza_vettore(vet);

    // Ordinamento crescente
    ordina_vettore(vet);
    printf("Dopo ordinamento:         ");
    visualizza_vettore(vet);
    printf("Ora sono ancora uguali?   %s\n\n", confronta_vettori(vet, vet_copia) ? "SI (1)" : "NO (0)");


    // =========================================================================
    // 4. PUNTATORE A STRINGA (char*) E ARITMETICA DEI PUNTATORI
    // =========================================================================
    printf("=== 4. PUNTATORE A STRINGA (char*) ===\n");

    char s[10] = {'c', 'i', 'a', 'o', '\0'};
    char s_pal[] = "anna";

    // Ogni char occupa 1 byte: s + i avanza di i * 1 byte
    printf("Dimensione unità di storage per char: %lu byte\n", (unsigned long)sizeof(char));
    printf("Stringa s: %s -> Primo carattere *s: '%c' (indirizzo s: %p), secondo *(s+1): '%c' (indirizzo s+1: %p)\n",
           s, *s, (void*)s, *(s + 1), (void*)(s + 1));

    printf("'%s' ha tutti caratteri minuscoli? %s\n", s, tutti_minuscoli(s) ? "SI (1)" : "NO (0)");
    printf("'%s' e' palindroma? %s\n", s, palindroma(s) ? "SI (1)" : "NO (0)");
    printf("'%s' e' palindroma? %s\n\n", s_pal, palindroma(s_pal) ? "SI (1)" : "NO (0)");


    // =========================================================================
    // 5. MATRICI IN MEMORIA (ROW-MAJOR) E SINONIMI (2D)
    // =========================================================================
    printf("=== 5. MATRICI IN MEMORIA E SINONIMI 2D ===\n");

    int m[R][C] = {{1, 2, 3}, {4, 5, 6}};

    // m ha tipo int (*)[C] (puntatore a riga). m + 1 salta di C * sizeof(int) = 3 * 4 = 12 byte!
    // *(m + r) ha tipo int* (puntatore al primo elemento della riga r, cioè &m[r][0]).
    printf("Indirizzo riga 0 (m):   %p | Indirizzo riga 1 (m+1): %p (differenza: %lu byte = %d colonne * %lu byte)\n",
           (void*)m, (void*)(m + 1), (unsigned long)((char*)(m + 1) - (char*)m), C, (unsigned long)sizeof(int));

    printf("Elemento [1][2] -> Valore *(*(m+1)+2): %d [sinonimo m[1][2]: %d] | Indirizzo *(m+1)+2: %p\n\n",
           *(*(m + 1) + 2), m[1][2], (void*)(*(m + 1) + 2));


    // =========================================================================
    // 6. FUNZIONI CON ARITMETICA ESPLICITA SULLE MATRICI
    // =========================================================================
    printf("=== 6. OPERAZIONI SU MATRICI CON ARITMETICA ESPLICITA ===\n");

    int m_copia[R][C];

    printf("Matrice m:\n");
    visualizza_matrice(&m[0]); // &m[0] equivale a m

    copia_matrice(m, m_copia);
    printf("Matrice m_copia uguale a m? %s\n", confronta_matrici(m, m_copia) ? "SI (1)" : "NO (0)");
    printf("Massimo della riga 0: %d\n", massimo_riga(m, 0));
    printf("Massimo della colonna 2: %d\n\n", massimo_colonna(m, 2));


    // =========================================================================
    // 7. VETTORE DI STRINGHE COME MATRICE DI CARATTERI
    // =========================================================================
    printf("=== 7. VETTORE DI STRINGHE (char (*m)[LEN_STR]) ===\n");

    char nomi[NUM_STR][LEN_STR] = {"Andrea", "Mario", "Luigi", "Gianni", "Giovanni"};

    printf("Elenco iniziale: ");
    visualizza_vettore_stringhe(&nomi[0]);

    // *(nomi + r) è la stringa r-esima (char*), *(*(nomi + r) + c) è il carattere c-esimo (char)
    printf("Terza stringa *(nomi+2): %s | Quarto carattere della prima stringa *(*(nomi+0)+3): '%c'\n",
           *(nomi + 2), *(*(nomi + 0) + 3));

    printf("Iniziano tutte con consonante maiuscola? %s\n", tutte_consonanti(nomi) ? "SI (1)" : "NO (0)");
    printf("Esiste almeno una stringa che finisce con consonante minuscola? %s\n",
           esiste_consonante(nomi) ? "SI (1)" : "NO (0)");
    printf("Le stringhe sono in ordine alfabetico? %s\n", ordine_stringhe(nomi) ? "SI (1)" : "NO (0)");

    ordina_vettore_stringhe(nomi);
    printf("Elenco ordinato: ");
    visualizza_vettore_stringhe(nomi);
    printf("Ora sono in ordine alfabetico? %s\n\n", ordine_stringhe(nomi) ? "SI (1)" : "NO (0)");


    // =========================================================================
    // 8. INPUT DA TASTIERA CON ARITMETICA ESPLICITA (scanf)
    // =========================================================================
    printf("=== 8. CARICAMENTO DA TASTIERA TRAMITE PUNTATORI ===\n");

    int vet_utente[DIM];
    int mat_utente[R][C];
    char str_utente[NUM_STR][LEN_STR];

    printf("--- Caricamento vettore di %d interi ---\n", DIM);
    carica_vettore(&vet_utente[0]);
    printf("Vettore inserito: ");
    visualizza_vettore(vet_utente);

    printf("\n--- Caricamento matrice %dx%d di interi ---\n", R, C);
    carica_matrice(&mat_utente[0]);
    printf("Matrice inserita:\n");
    visualizza_matrice(mat_utente);

    printf("\n--- Caricamento vettore di %d stringhe ---\n", NUM_STR);
    carica_vettore_stringhe(&str_utente[0]);
    printf("Stringhe inserite: ");
    visualizza_vettore_stringhe(str_utente);

    return 0;
}


// =========================================================================
// IMPLEMENTAZIONE FUNZIONI: VETTORI DI INTERI
// =========================================================================

void carica_vettore(int* v) {
    int i;
    for (i = 0; i < DIM; i++) {
        printf("Inserire il valore con indice %d: ", i);
        scanf("%d", v + i);              // v + i equivale a &v[i]
    }
}

void visualizza_vettore(int* v) {
    int i;
    for (i = 0; i < DIM; i++)
        printf("%d: %d\t", i, *(v + i)); // *(v + i) equivale a v[i]
    printf("\n");
}

void copia_vettore(int* v, int* w) {
    int i;
    for (i = 0; i < DIM; i++)
        *(w + i) = *(v + i);             // equivale a w[i] = v[i]
}

int confronta_vettori(int* v, int* w) {
    int i, uguali = 1;
    for (i = 0; i < DIM && uguali; i++)
        if (*(v + i) != *(w + i))        // equivale a if (v[i] != w[i])
            uguali = 0;
    return uguali;
}

void ordina_vettore(int* v) {
    int i, j, k;
    for (i = 0; i < DIM - 1; i++)
        for (j = i + 1; j < DIM; j++)
            if (*(v + i) > *(v + j)) {   // equivale a if (v[i] > v[j])
                k = *(v + i);            // equivale a k = v[i]
                *(v + i) = *(v + j);     // equivale a v[i] = v[j]
                *(v + j) = k;            // equivale a v[j] = k
            }
}

void shift_sinistra_circolare(int* v) {
    int i, k;
    k = *v;                              // equivale a k = v[0]
    for (i = 0; i < DIM - 1; i++)
        *(v + i) = *(v + i + 1);         // equivale a v[i] = v[i + 1]
    *(v + DIM - 1) = k;                  // equivale a v[DIM - 1] = k
}

void shift_destra_circolare(int* v) {
    int i, k;
    k = *(v + DIM - 1);                  // equivale a k = v[DIM - 1]
    for (i = DIM - 1; i > 0; i--)
        *(v + i) = *(v + i - 1);         // equivale a v[i] = v[i - 1]
    *v = k;                              // equivale a v[0] = k
}


// =========================================================================
// IMPLEMENTAZIONE FUNZIONI: STRINGHE
// =========================================================================

int tutti_minuscoli(char* s) {
    int i, minus = 1;
    for (i = 0; *(s + i) != '\0' && minus; i++)   // *(s + i) equivale a s[i]
        if (*(s + i) < 'a' || *(s + i) > 'z')
            minus = 0;
    return minus;
}

int palindroma(char* s) {
    int i = 0;
    int j = (int)strlen(s) - 1;
    int pal = 1;
    while (i < j && pal) {
        if (*(s + i) != *(s + j))        // equivale a if (s[i] != s[j])
            pal = 0;
        else {
            i++;
            j--;
        }
    }
    return pal;
}


// =========================================================================
// IMPLEMENTAZIONE FUNZIONI: MATRICI DI INTERI
// =========================================================================

void carica_matrice(int (*m)[C]) {
    int r, c;
    for (r = 0; r < R; r++)
        for (c = 0; c < C; c++) {
            printf("Inserire il valore su riga %d colonna %d: ", r, c);
            scanf("%d", *(m + r) + c);   // *(m + r) + c equivale a &m[r][c]
        }
}

void visualizza_matrice(int (*m)[C]) {
    int r, c;
    for (r = 0; r < R; r++) {
        for (c = 0; c < C; c++)
            printf("%d\t", *(*(m + r) + c)); // *(*(m + r) + c) equivale a m[r][c]
        printf("\n");
    }
}

void copia_matrice(int (*m)[C], int (*w)[C]) {
    int r, c;
    for (r = 0; r < R; r++)
        for (c = 0; c < C; c++)
            *(*(w + r) + c) = *(*(m + r) + c); // equivale a w[r][c] = m[r][c]
}

int confronta_matrici(int (*m)[C], int (*w)[C]) {
    int r, c, uguali = 1;
    for (r = 0; r < R && uguali; r++)
        for (c = 0; c < C && uguali; c++)
            if (*(*(w + r) + c) != *(*(m + r) + c)) // equivale a w[r][c] != m[r][c]
                uguali = 0;
    return uguali;
}

int massimo_riga(int (*m)[C], int r) {
    int c, massimo;
    for (c = 0; c < C; c++) {
        if (c == 0)
            massimo = *(*(m + r) + c);
        else if (*(*(m + r) + c) > massimo)
            massimo = *(*(m + r) + c);
    }
    return massimo;
}

int massimo_colonna(int (*m)[C], int c) {
    int r, massimo;
    for (r = 0; r < R; r++) {
        if (r == 0)
            massimo = *(*(m + r) + c);
        else if (*(*(m + r) + c) > massimo)
            massimo = *(*(m + r) + c);
    }
    return massimo;
}


// =========================================================================
// IMPLEMENTAZIONE FUNZIONI: VETTORI DI STRINGHE (MATRICI DI CHAR)
// =========================================================================

void carica_vettore_stringhe(char (*m)[LEN_STR]) {
    int r;
    for (r = 0; r < NUM_STR; r++) {
        printf("Inserire la stringa con indice %d: ", r);
        scanf("%19s", *(m + r));         // *(m + r) equivale a m[r] (indirizzo 1° char, tipo char*)
    }
}

void visualizza_vettore_stringhe(char (*m)[LEN_STR]) {
    int r;
    for (r = 0; r < NUM_STR; r++)
        printf("%d: %s\t", r, *(m + r)); // *(m + r) equivale a m[r]
    printf("\n");
}

// Verifica che tutte le stringhe inizino con una consonante maiuscola
int tutte_consonanti(char (*m)[LEN_STR]) {
    int r, consonanti = 1;
    for (r = 0; r < NUM_STR && consonanti; r++) {
        char primo = *(*(m + r) + 0);    // *(*(m + r) + 0) equivale a m[r][0]
        if (!(isupper((unsigned char)primo) &&
              primo != 'A' && primo != 'E' && primo != 'I' && primo != 'O' && primo != 'U'))
            consonanti = 0;
    }
    return consonanti;
}

// Verifica se esiste almeno una stringa che termina con una consonante minuscola
int esiste_consonante(char (*m)[LEN_STR]) {
    int r, len, consonante = 0;
    for (r = 0; r < NUM_STR && !consonante; r++) {
        len = (int)strlen(*(m + r));
        if (len > 0) {
            char ultimo = *(*(m + r) + len - 1); // *(*(m + r) + len - 1) equivale a m[r][len - 1]
            if (islower((unsigned char)ultimo) &&
                ultimo != 'a' && ultimo != 'e' && ultimo != 'i' && ultimo != 'o' && ultimo != 'u')
                consonante = 1;
        }
    }
    return consonante;
}

// Verifica se le stringhe sono ordinate alfabeticamente in modo crescente
int ordine_stringhe(char (*m)[LEN_STR]) {
    int r, ordine = 1;
    for (r = 1; r < NUM_STR && ordine; r++)
        if (strcmp(*(m + r - 1), *(m + r)) > 0) // equivale a strcmp(m[r - 1], m[r]) > 0
            ordine = 0;
    return ordine;
}

// Ordina alfabeticamente il vettore di stringhe
void ordina_vettore_stringhe(char (*m)[LEN_STR]) {
    int i, j;
    char k[LEN_STR];
    for (i = 0; i < NUM_STR - 1; i++)
        for (j = i + 1; j < NUM_STR; j++)
            if (strcmp(*(m + i), *(m + j)) > 0) { // equivale a strcmp(m[i], m[j]) > 0
                strcpy(&k[0], *(m + i));          // equivale a strcpy(k, m[i])
                strcpy(*(m + i), *(m + j));       // equivale a strcpy(m[i], m[j])
                strcpy(*(m + j), &k[0]);          // equivale a strcpy(m[j], k)
            }
}