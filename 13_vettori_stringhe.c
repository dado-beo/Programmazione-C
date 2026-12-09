/*
- =====================================================================================
- NOME FILE: 13_vettori_stringhe.c
- CORSO: Programmazione C (UPO)
- ARGOMENTO: Vettori di stringhe (Matrici di caratteri), Funzioni, Passaggio per
-            riferimento, Copia, Confronto, Ricerca e Ordinamento (Selection Sort)
- =====================================================================================
*
- --- NOTE SULLA TEORIA (Tratte dalle slide) ---
1. DEFINIZIONE E RAPPRESENTAZIONE IN MEMORIA:
   - Un vettore di stringhe e' un vettore in cui ogni elemento e' una stringa.
   - Si realizza con una matrice di caratteri: char m[R][C];
   - R = numero di righe (quantita' massima di stringhe nel vettore).
   - C = numero di colonne (ogni stringa puo' contenere al massimo C-1 caratteri).
   - L'ultimo carattere utile di ogni stringa DEVE essere '\0' (terminatore di stringa).

2. ACCESSO AGLI ELEMENTI:
   - m[r]    -> identifica l'intera stringa alla riga (indice) r.
   - m[r][c] -> identifica il singolo carattere alla colonna c della stringa di riga r.

3. ASSEGNAMENTO DI STRINGHE AL VETTORE:
   - Inizializzazione contestuale alla dichiarazione: char m[5][20] = {"Andrea", "Mario", ...};
   - Tramite strcpy (libreria <string.h>): strcpy(m[0], "Andrea");
   - Carattere per carattere con '=': m[0][0] = 'A'; ... m[0][6] = '\0';
   - Da tastiera con scanf: scanf("%s", m[r]); (NON si mette '&' perche' m[r] e' gia' un indirizzo).

4. PASSAGGIO ALLE FUNZIONI (SEMPRE PER RIFERIMENTO):
   - In C i vettori di stringhe sono sempre passati per riferimento (indirizzo), mai per valore.
   - Nell'invocazione: 'vet' equivale a '&vet[0]' (indirizzo della prima riga/stringa).
   - Nella dichiarazione del parametro: 'char m[][C]' equivale a 'char (*m)[C]'
     (puntatore a un array di C caratteri). La dimensione C delle colonne e' obbligatoria.
   - La funzione opera direttamente sul vettore originale dichiarato nel main.

5. DIVIETI ASSOLUTI (ERRORI COMUNI):
   - NON si puo' assegnare un vettore a un altro con '=' (es. w = m; -> ERRORE! Significherebbe &w[0] = &m[0]).
     Bisogna copiare stringa per stringa in un ciclo usando strcpy(w[r], m[r]).
   - NON si possono confrontare due vettori con '==' (es. if (m == w) -> ERRORE! Confronta gli indirizzi &m[0] == &w[0]).
     Bisogna confrontare stringa per stringa in un ciclo usando strcmp(m[r], w[r]).

6. CONFRONTO TRA STRINGHE (strcmp):
   - strcmp(s, w) == 0 -> s e w sono identiche.
   - strcmp(s, w) > 0  -> s segue w in ordine alfabetico (ASCII).
   - strcmp(s, w) < 0  -> s precede w in ordine alfabetico (ASCII).
*/

#include <stdio.h>
#include <string.h> // Necessaria per: strcpy, strcmp, strlen, strchr, strstr
#include <ctype.h>  // Necessaria per: isupper, islower

// Costanti simboliche per le dimensioni della matrice di caratteri
#define R 5   // Numero di stringhe (righe)
#define C 20  // Lunghezza massima di ogni riga (max 19 caratteri + '\0')

// =========================================================================
// DEFINIZIONE DELLE FUNZIONI (Tratte dalle slide)
// =========================================================================

// 1. CARICAMENTO DA TASTIERA (Slide 11)
// Parametro: char m[][C] (equivale a char (*m)[C])
void carica_vettore(char m[][C]) {
    int r;
    for (r = 0; r < R; r++) {
        printf("Inserire la stringa con indice %d (max %d caratteri, senza spazi): ", r, C - 1);
        scanf("%19s", m[r]); // m[r] e' gia' l'indirizzo della riga r; %19s evita overflow del buffer
    }
}

// 2. VISUALIZZAZIONE SU RIGA SINGOLA (Slide 12)
// Stampa nel formato "indice: stringa" separati da tabulazione
void visualizza_vettore(char m[][C]) {
    int r;
    for (r = 0; r < R; r++) {
        printf("%d: %s\t", r, m[r]);
    }
    printf("\n");
}

// 3. VISUALIZZAZIONE SU DUE COLONNE (Slide 13)
void visualizza_vettore_colonne(char m[][C]) {
    int r;
    printf("indici:\tstringhe\n");
    for (r = 0; r < R; r++) {
        printf("%d\t%s\n", r, m[r]);
    }
}

// 4. USO ESPLICITO DEI PUNTATORI (Slide 16)
// Dimostra che char (*m)[C] e' identico a char m[][C]
void visualizza_con_puntatore(char (*m)[C]) {
    int r;
    printf("[Accesso tramite puntatore char (*m)[C]]: ");
    for (r = 0; r < R; r++) {
        printf("%s ", m[r]);
    }
    printf("\n");
}

// 5. CARICAMENTO AUTOMATICO DI STRINGHE SUCCESSIVE (Slide 18)
// Copia la stringa s nella prima riga e incrementa ogni volta l'ultimo carattere
// Esempio: "Andrea" -> "Andreb" -> "Andrec" -> "Andred" -> "Andree"
void carica_stringhe_successive(char m[][C], char s[]) {
    int r, len;
    for (r = 0; r < R; r++) {
        strcpy(m[r], s);
        len = (int)strlen(s);
        if (len > 0) {
            s[len - 1]++; // Incrementa il codice ASCII dell'ultimo carattere della stringa
        }
    }
}

// 6. COPIA DI UN VETTORE DI STRINGHE IN UN ALTRO (Slide 20)
// Sostituisce l'operazione illegale w = m;
void copia_vettore(char m[][C], char w[][C]) {
    int r;
    for (r = 0; r < R; r++) {
        strcpy(w[r], m[r]);
    }
}

// 7. UGUAGLIANZA TRA DUE VETTORI DI STRINGHE (Slide 25)
// Restituisce 1 se tutti gli elementi corrispondenti sono uguali, 0 altrimenti.
// Sostituisce l'operazione errata (m == w).
int confronta_vettori(char m[][C], char w[][C]) {
    int uguali, r;
    uguali = 1; // Si assume inizialmente che i vettori siano uguali (flag = 1)

    // Il ciclo prosegue finche' ci sono righe E i vettori risultano ancora uguali
    for (r = 0; r < R && uguali; r++) {
        if (strcmp(m[r], w[r]) != 0) {
            uguali = 0; // Trovata una coppia diversa: i vettori sono diversi
        }
    }
    return uguali;
}

// 8. VERIFICA PROPRIETA' PER TUTTE LE STRINGHE (Slide 27)
// Verifica se TUTTE le stringhe iniziano con una consonante maiuscola.
// Restituisce 1 (vero) oppure 0 (falso).
int tutte_consonanti(char m[][C]) {
    int r, consonanti;
    consonanti = 1; // Si assume che la proprieta' sia vera per tutte le stringhe

    for (r = 0; r < R && consonanti; r++) {
        // Se il primo carattere m[r][0] NON e' una consonante maiuscola...
        if (!(isupper((unsigned char)m[r][0]) &&
              m[r][0] != 'A' && m[r][0] != 'E' &&
              m[r][0] != 'I' && m[r][0] != 'O' && m[r][0] != 'U')) {
            consonanti = 0; // ...la proprieta' globale diventa falsa
        }
    }
    return consonanti;
}

// 9. VERIFICA PROPRIETA' PER ALMENO UNA STRINGA (Slide 28)
// Verifica se ALMENO UNA stringa termina con una consonante minuscola.
// Restituisce 1 (vero) oppure 0 (falso).
int esiste_consonante(char m[][C]) {
    int r, len, consonante;
    consonante = 0; // Si assume inizialmente che nessuna stringa soddisfi la proprieta'

    for (r = 0; r < R && !consonante; r++) {
        len = (int)strlen(m[r]);
        if (len > 0 && islower((unsigned char)m[r][len - 1]) &&
            m[r][len - 1] != 'a' && m[r][len - 1] != 'e' &&
            m[r][len - 1] != 'i' && m[r][len - 1] != 'o' && m[r][len - 1] != 'u') {
            consonante = 1; // Trovata almeno una stringa valida: interrompe la ricerca
        }
    }
    return consonante;
}

// 10. RICERCA DI UN CARATTERE c (Slide 29)
// Verifica se almeno una stringa del vettore contiene il carattere c.
// Utilizza strchr(stringa, carattere) che restituisce NULL se il carattere e' assente.
int cerca_carattere(char m[][C], char c) {
    int r, presente;
    presente = 0;

    for (r = 0; r < R && !presente; r++) {
        if (strchr(m[r], c) != NULL) {
            presente = 1; // Carattere trovato nella stringa m[r]
        }
    }
    return presente;
}

// 11. RICERCA DI UNA SOTTOSTRINGA s (Slide 30)
// Verifica se almeno una stringa del vettore contiene la sottostringa s.
// Utilizza strstr(stringa, sottostringa) che restituisce NULL se la sottostringa e' assente.
int cerca_sottostringa(char m[][C], char s[]) {
    int r, presente;
    presente = 0;

    for (r = 0; r < R && !presente; r++) {
        if (strstr(m[r], s) != NULL) {
            presente = 1; // Sottostringa trovata all'interno di m[r]
        }
    }
    return presente;
}

// 12. RICERCA DI UNA STRINGA ESATTA s (Slide 32)
// Verifica se nel vettore e' presente almeno una stringa identica a s.
// Utilizza strcmp(m[r], s) == 0.
int cerca_stringa(char m[][C], char s[]) {
    int r, presente;
    presente = 0;

    for (r = 0; r < R && !presente; r++) {
        if (strcmp(m[r], s) == 0) {
            presente = 1; // Trovata corrispondenza esatta
        }
    }
    return presente;
}

// 13. VERIFICA ORDINAMENTO ALFABETICO (Slide 33)
// Controlla se ogni stringa e' in ordine alfabetico rispetto alla precedente.
// Restituisce 1 se il vettore e' ordinato, 0 altrimenti.
int ordine_stringa(char m[][C]) {
    int r, ordine;
    ordine = 1; // Si assume che il vettore sia gia' ordinato

    // Si parte da r = 1 per confrontare ogni elemento m[r] con il precedente m[r-1]
    for (r = 1; r < R && ordine; r++) {
        if (strcmp(m[r - 1], m[r]) > 0) {
            ordine = 0; // m[r-1] segue m[r]: il vettore non e' ordinato
        }
    }
    return ordine;
}

// 14. ORDINAMENTO DEL VETTORE: SELECTION SORT (Slide 34)
// Ordina le stringhe in ordine alfabetico crescente (A -> Z) scambiandole con strcpy.
void ordina_vettore(char m[][C]) {
    int i, j;
    char k[C]; // Stringa temporanea di appoggio per effettuare lo scambio

    for (i = 0; i < R - 1; i++) {         // Dalla prima alla penultima posizione
        for (j = i + 1; j < R; j++) {     // Confronta con tutte le posizioni successive
            if (strcmp(m[i], m[j]) > 0) { // Se m[i] segue alfabeticamente m[j], scambia
                strcpy(k, m[i]);
                strcpy(m[i], m[j]);
                strcpy(m[j], k);
            }
        }
    }
}

// =========================================================================
// PROGRAMMA PRINCIPALE (main)
// =========================================================================
int main(void) {

    // =========================================================================
    // 1. DICHIARAZIONE, INIZIALIZZAZIONE E MEMORIA (sizeof)
    // =========================================================================
    printf("=== 1. DICHIARAZIONE E MEMORIA ===\n");

    // Dichiarazione con assegnamento contestuale (R=5 stringhe, max C-1=19 caratteri ciascuna)
    // Il terminatore '\0' viene inserito automaticamente in fondo a ogni stringa.
    char m[R][C] = {"Andrea", "Mario", "Luigi", "Gianni", "Giovanni"};

    // Equivalente a scrivere carattere per carattere:
    // char m[5][20] = { {'A','n','d','r','e','a','\0'}, {'M','a','r','i','o','\0'}, ... };

    printf("Matrice char m[%d][%d] dichiarata.\n", R, C);
    printf("Occupazione totale in memoria: %lu byte (%d righe x %d colonne x %lu byte).\n",
           (unsigned long)sizeof(m), R, C, (unsigned long)sizeof(char));
    printf("Occupazione di una singola riga m[0]: %lu byte.\n\n", (unsigned long)sizeof(m[0]));

    // =========================================================================
    // 2. ACCESSO A INTERE STRINGHE E SINGOLI CARATTERI
    // =========================================================================
    printf("=== 2. ACCESSO A STRINGHE E CARATTERI ===\n");

    // m[r] accede all'intera stringa di riga r
    printf("Prima stringa m[0]: %s\n", m[0]);     // "Andrea"
    printf("Seconda stringa m[1]: %s\n", m[1]);   // "Mario"

    // m[r][c] accede al singolo carattere alla colonna c della stringa r
    printf("Quarto carattere di Andrea m[0][3]: %c\n", m[0][3]); // 'r' (indici: 0='A', 1='n', 2='d', 3='r')
    printf("Terzo carattere di Mario m[1][2]: %c\n\n", m[1][2]);  // 'r' (indici: 0='M', 1='a', 2='r')

    // =========================================================================
    // 3. VISUALIZZAZIONE E ASSEGNAMENTO DIRETTO (strcpy e '=')
    // =========================================================================
    printf("=== 3. VISUALIZZAZIONE E MODIFICA ===\n");
    printf("Contenuto iniziale del vettore:\n");
    visualizza_vettore(m);

    // Modifica di un'intera riga tramite strcpy
    strcpy(m[2], "Marco"); // Sostituisce "Luigi" con "Marco"
    // Modifica di un singolo carattere tramite '='
    m[2][4] = 'a';         // Trasforma "Marco" in "Marca"
    printf("Dopo strcpy(m[2], \"Marco\") e m[2][4] = 'a':\n");
    visualizza_vettore_colonne(m);

    // Ripristino "Luigi" per gli esempi successivi
    strcpy(m[2], "Luigi");
    printf("\n");

    // =========================================================================
    // 4. PASSAGGIO PER RIFERIMENTO E PUNTATORI ESPLICITI
    // =========================================================================
    printf("=== 4. PASSAGGIO PER RIFERIMENTO ===\n");
    // Scrivere visualizza_con_puntatore(m) oppure visualizza_con_puntatore(&m[0]) e' identico!
    visualizza_con_puntatore(&m[0]);
    printf("\n");

    // =========================================================================
    // 5. CARICAMENTO AUTOMATICO DI STRINGHE SUCCESSIVE
    // =========================================================================
    printf("=== 5. CARICAMENTO AUTOMATICO ===\n");
    char vet_auto[R][C];
    char seme[C] = "Andrea"; // Stringa di partenza (verra' modificata dalla funzione)

    carica_stringhe_successive(vet_auto, seme);
    printf("Stringhe generate automaticamente a partire da \"Andrea\":\n");
    visualizza_vettore(vet_auto);
    printf("\n");

    // =========================================================================
    // 6. COPIA E UGUAGLIANZA TRA VETTORI DI STRINGHE
    // =========================================================================
    printf("=== 6. COPIA E CONFRONTO TRA VETTORI ===\n");
    char copia[R][C];

    // RICORDA: copia = m; E' ILLEGALE in C! Si usa la funzione con ciclo di strcpy:
    copia_vettore(m, copia);
    printf("Vettore 'copia' ottenuto da 'm':\n");
    visualizza_vettore(copia);

    // RICORDA: if (m == copia) CONFRONTA GLI INDIRIZZI (sempre falso)! Si usa confronta_vettori:
    if (confronta_vettori(m, copia) == 1) {
        printf("Esito confronto (m vs copia): I due vettori sono UGUALI.\n");
    } else {
        printf("Esito confronto (m vs copia): I due vettori sono DIVERSI.\n");
    }

    // Modifichiamo un elemento nella copia e riconfrontiamo
    strcpy(copia[1], "Maria");
    printf("Dopo aver cambiato copia[1] in \"Maria\": ");
    if (confronta_vettori(m, copia) == 1) {
        printf("UGUALI.\n\n");
    } else {
        printf("DIVERSI (almeno una stringa non coincide).\n\n");
    }

    // =========================================================================
    // 7. VERIFICA DI PROPRIETA' (UNIVERSALE ED ESISTENZIALE)
    // =========================================================================
    printf("=== 7. VERIFICA PROPRIETA' SULLE STRINGHE ===\n");
    // Sul vettore m = {"Andrea", "Mario", "Luigi", "Gianni", "Giovanni"}
    printf("Tutte le stringhe iniziano con consonante maiuscola? %s (risultato: %d)\n",
           tutte_consonanti(m) ? "SI" : "NO", tutte_consonanti(m)); // NO (Andrea inizia per 'A')

    printf("Almeno una stringa termina con consonante minuscola? %s (risultato: %d)\n\n",
           esiste_consonante(m) ? "SI" : "NO", esiste_consonante(m)); // NO (finiscono tutte per vocale)

    // =========================================================================
    // 8. RICERCA DI CARATTERI, SOTTOSTRINGHE E STRINGHE ESATTE
    // =========================================================================
    printf("=== 8. RICERCHE NEL VETTORE ===\n");
    char car_cercato = 'o';
    char sub_cercata[] = "ann";
    char str_cercata[] = "Luigi";

    printf("Carattere '%c' presente in almeno una stringa? %s\n",
           car_cercato, cerca_carattere(m, car_cercato) ? "PRESENTE" : "ASSENTE");

    printf("Sottostringa \"%s\" presente in almeno una stringa? %s\n",
           sub_cercata, cerca_sottostringa(m, sub_cercata) ? "PRESENTE" : "ASSENTE");

    printf("Stringa esatta \"%s\" presente nel vettore? %s\n\n",
           str_cercata, cerca_stringa(m, str_cercata) ? "PRESENTE" : "ASSENTE");

    // =========================================================================
    // 9. CONTROLLO ORDINAMENTO E SELECTION SORT
    // =========================================================================
    printf("=== 9. ORDINAMENTO ALFABETICO (SELECTION SORT) ===\n");
    printf("Prima dell'ordinamento -> ");
    visualizza_vettore(m);
    printf("Il vettore e' ordinato? %s (risultato: %d)\n",
           ordine_stringa(m) ? "SI" : "NO", ordine_stringa(m));

    // Esecuzione del Selection Sort
    ordina_vettore(m);

    printf("Dopo ordina_vettore(m)  -> ");
    visualizza_vettore(m);
    printf("Il vettore e' ora ordinato? %s (risultato: %d)\n\n",
           ordine_stringa(m) ? "SI" : "NO", ordine_stringa(m));

    // =========================================================================
    // 10. INPUT INTERATTIVO DA TASTIERA (carica_vettore)
    // =========================================================================
    printf("=== 10. PROVA INTERATTIVA DA TASTIERA ===\n");
    char utente_vet[R][C];

    printf("Inserisci %d nomi da tastiera per testarli:\n", R);
    carica_vettore(utente_vet);

    printf("\n--- RIEPILOGO VETTORE INSERITO ---\n");
    visualizza_vettore_colonne(utente_vet);

    printf("\n--- RIEPILOGO VETTORE ORDINATO ---\n");
    ordina_vettore(utente_vet);
    visualizza_vettore(utente_vet);

    return 0;
}