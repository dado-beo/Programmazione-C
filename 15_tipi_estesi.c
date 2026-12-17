/*
- =====================================================================================
- NOME FILE: 15_tipi_estesi.c
- CORSO: Programmazione C (UPO)
- ARGOMENTO: Tipi estesi (interi e virgola mobile), Overflow, Basi numeriche,
-            Notazione scientifica e Conversioni di tipo (implicite ed esplicite)
- =====================================================================================
*
- Per compilarlo correttamente (collegando <math.h> e 
- visualizzando gli eventuali warning sulle conversioni implicite citati nelle slide), usa:  
- gcc -Wall -Wconversion 15_tipi_estesi.c -o 15_tipi_estesi -lm
-
- --- NOTE SULLA TEORIA (Tratte dalle slide) ---
- 1. INIZIALIZZAZIONE:
-    Subito dopo la dichiarazione, una variabile contiene 0 oppure un valore "sporco"
-    residuo in RAM. Inizializzare SEMPRE le variabili prima di usarle.
-       
- 2. INTERI CON SEGNO, SENZA SEGNO E ESTESI:
-    - int (signed): 4 byte (32 bit: 1 bit segno + 31 bit valore). Max: 2^31 - 1 = 2147483647.
-    - unsigned int: 4 byte (32 bit per il valore, niente negativi). Max: 2^32 - 1 = 4294967295.
-    - long int: intero con segno che può occupare più spazio di int (es. 8 byte su sistemi 64 bit).
-    - unsigned long int: stessi byte di long int, ma senza segno (1° bit usato per il valore).
-    Scala valore assoluto massimo: int < unsigned int < long int < unsigned long int.
-    Libreria <limits.h>: fornisce INT_MAX, UINT_MAX, LONG_MAX, ULONG_MAX.
-    Formati printf/scanf: %d (int), %u (unsigned int), %ld (long int), %lu (unsigned long int).
-
- 3. OVERFLOW:
-    Memorizzazione di un valore più grande dello spazio destinato al tipo.
-    Compilatore ed esecuzione NON segnalano errori: il programma prosegue con risultati errati!
-    Esempio fattoriale: overflow da 13! con int/unsigned int, da 21! con long/unsigned long int.
-
- 4. BASI NUMERICHE (10, 8, 16):
-    - Decimale (base 10): cifre 0-9, nessun prefisso (es. 12). Formato: %d
-    - Ottale (base 8): cifre 0-7, prefisso 0 (es. 014). Formati: %o (senza prefisso), %#o (con 0)
-    - Esadecimale (base 16): cifre 0-9 e A-F, prefisso 0x o 0X (es. 0xc). Formati: %x, %#x (con 0x)
-
- 5. VIRGOLA MOBILE (FLOATING POINT):
-    Rappresentazione N = M * B^E (M = mantissa, B = base, E = esponente).
-    - float (precisione singola): 32 bit (1 segno, 8 esp., 23 mantissa), ~6 cifre, +/-3.4e38.
-    - double (precisione doppia): 64 bit (1 segno, 11 esp., 52 mantissa), ~15 cifre, +/-1.7e308.
-    - long double (precisione estesa): >= 79 bit, ~18 cifre, +/-1.19e4932.
-    Libreria <float.h>: fornisce FLT_MAX, DBL_MAX, LDBL_MAX.
-    Formati printf/scanf: %f/%e (float), %lf/%le (double), %Lf/%Le (long double).
-
- 6. CONVERSIONI DI TIPO:
-    Possono avvenire in: assegnamenti (=), chiamate di funzione, espressioni aritmetiche miste.
-    A) IMPLICITE (automatiche):
-       - Promozione: da tipo più piccolo a tipo più grande (es. int -> float).
-       - Retrocessione: da tipo più grande a tipo più piccolo (es. float -> int, perde i decimali).
-       - In un assegnamento (=), il valore a destra è convertito nel tipo della variabile a sinistra.
-       - ATTENZIONE LETTERALI: 3.275 o 3.0 sono interpretati come 'double'; 3 come 'int';
-         aggiungere 'f' (es. 3.275f, 3.0f) per indicare un letterale 'float' senza conversioni.
-       - In operazioni aritmetiche (+, -, *, /): gli operandi devono essere omogenei;
-         un intero con un virgola mobile è promosso a virgola mobile; in generale il tipo
-         inferiore viene promosso a quello superiore (che sarà anche il tipo del risultato).
-       - WARNING: Non sono illegali in C. Per individuarle compilare con:
-         gcc -Wall -Wconversion 15_tipi_estesi.c -o 15_tipi_estesi -lm
-    B) ESPLICITE (CASTING):
-       - Sintassi: (tipo) espressione
-       - L'operatore di cast ha PRECEDENZA rispetto agli operatori aritmetici!
*/

#include <stdio.h>
#include <limits.h> // Per i valori massimi degli interi (INT_MAX, UINT_MAX, LONG_MAX, ULONG_MAX)
#include <float.h>  // Per i valori massimi dei floating point (FLT_MAX, DBL_MAX, LDBL_MAX)
#include <math.h>   // Per sqrt/sqrtf/sqrtl e pow/powf/powl (compilare con -lm)

// COSTANTE SIMBOLICA per dimostrare l'overflow con int (2 miliardi)
#define BIG 2000000000

// =========================================================================
// FUNZIONI DI SUPPORTO (FATTORIALE CON TIPI DIVERSI)
// =========================================================================

// Calcola il fattoriale usando int (va in overflow da x = 13)
int fattoriale_int(int x) {
    int i, f = 1;
    for (i = 1; i <= x; i++) {
        f = f * i;
    }
    return f;
}

// Calcola il fattoriale usando long int (va in overflow da x = 21 su sistemi 64 bit)
long int fattoriale_long(long int x) {
    long int i, f = 1;
    for (i = 1; i <= x; i++) {
        f = f * i;
    }
    return f;
}

int main(void) {

    // =========================================================================
    // 1. INIZIALIZZAZIONE DELLE VARIABILI E MEMORIA (RAM)
    // =========================================================================
    printf("=== 1. INIZIALIZZAZIONE E MEMORIA ===\n");

    // Variabile dichiarata ma NON inizializzata: può contenere 0 o un valore "sporco"
    int number;
    printf("Valore iniziale (sporco o 0) di number: %d\n", number);
    // %p visualizza l'indirizzo di memoria in RAM (con & operatore di indirizzo)
    printf("Posizione in memoria di number: %p\n", (void *)&number);

    // Buona pratica: inizializzare sempre prima di usare in espressioni
    number = 0;
    printf("Dopo inizializzazione corretta, number vale: %d\n\n", number);

    // =========================================================================
    // 2. TIPI INTERI ESTESI: sizeof E VALORI MASSIMI (limits.h)
    // =========================================================================
    printf("=== 2. TIPI INTERI ESTESI: DIMENSIONE E LIMITI ===\n");

    // sizeof restituisce il numero di byte occupati da un tipo o da una variabile
    // NOTA: Su sistemi 64 bit (es. Linux/macOS) long int occupa 8 byte; su alcuni sistemi 4 byte.
    int dim_i = (int)sizeof(int);
    int dim_ui = (int)sizeof(unsigned int);
    int dim_li = (int)sizeof(long int);
    int dim_uli = (int)sizeof(unsigned long int);

    printf("int occupa %d bytes\n", dim_i);
    printf("unsigned int occupa %d bytes\n", dim_ui);
    printf("long int occupa %d bytes\n", dim_li);
    printf("unsigned long int occupa %d bytes\n\n", dim_uli);

    // Stampa dei valori massimi tramite le costanti di <limits.h> e i relativi formati
    printf("Valore massimo per int (%%d):                %d\n", INT_MAX);
    printf("Valore massimo per unsigned int (%%u):       %u\n", UINT_MAX);
    printf("Valore massimo per long int (%%ld):          %ld\n", LONG_MAX);
    printf("Valore massimo per unsigned long int (%%lu): %lu\n\n", ULONG_MAX);

    // =========================================================================
    // 3. OVERFLOW: SOMMA E CONFRONTO FATTORIALE
    // =========================================================================
    printf("=== 3. OVERFLOW SUGLI INTERI ===\n");

    // I due addendi (2 miliardi) stanno in un int, ma la loro somma (4 miliardi) supera INT_MAX!
    int addendo1 = BIG, addendo2 = BIG;
    int somma_ovf = addendo1 + addendo2;
    // Nessun errore in compilazione o esecuzione, ma il risultato è errato (negativo: -294967296)
    printf("Somma con overflow (%d + %d): %d (ERRATO!)\n\n", addendo1, addendo2, somma_ovf);

    // Dimostrazione overflow sul fattoriale (x! = 1 * 2 * ... * x)
    printf("Confronto fattoriale (int vs long int):\n");
    printf("12! -> int: %d | long int: %ld (entrambi corretti)\n",
           fattoriale_int(12), fattoriale_long(12));
    printf("13! -> int: %d (OVERFLOW!) | long int: %ld (corretto)\n",
           fattoriale_int(13), fattoriale_long(13));
    printf("20! -> long int: %ld (ultimo corretto su 64 bit)\n",
           fattoriale_long(20));
    printf("21! -> long int: %ld (OVERFLOW!)\n\n",
           fattoriale_long(21));

    // =========================================================================
    // 4. ASSEGNAMENTO E VISUALIZZAZIONE IN BASE 10, 8 E 16
    // =========================================================================
    printf("=== 4. INTERI IN BASE 10, 8 (OTTALE) E 16 (ESADECIMALE) ===\n");

    // I tre assegnamenti sono equivalenti: rappresentano tutti il numero 12 in base 10
    int a_dec = 12;   // Base 10 (decimale): nessun prefisso
    int a_oct = 014;  // Base 8  (ottale): prefisso 0 (1*8 + 4 = 12)
    int a_hex = 0xc;  // Base 16 (esadecimale): prefisso 0x o 0X (c = 12)

    printf("Assegnamenti equivalenti -> dec: %d, oct(014): %d, hex(0xc): %d\n", a_dec, a_oct, a_hex);
    printf("Valore in base 10 (%%d):                 %d\n", a_dec);
    printf("Valore in base 8 senza prefisso (%%o):   %o\n", a_dec);
    printf("Valore in base 8 con prefisso (%%#o):    %#o\n", a_dec);
    printf("Valore in base 16 senza prefisso (%%x):  %x\n", a_dec);
    printf("Valore in base 16 con prefisso (%%#x):   %#x\n\n", a_dec);

    // =========================================================================
    // 5. TIPI IN VIRGOLA MOBILE: sizeof, float.h E LIVELLI DI PRECISIONE
    // =========================================================================
    printf("=== 5. VIRGOLA MOBILE (FLOATING POINT) ===\n");

    int dim_f = (int)sizeof(float);
    int dim_d = (int)sizeof(double);
    int dim_ld = (int)sizeof(long double);

    printf("float occupa %d bytes\n", dim_f);
    printf("double occupa %d bytes\n", dim_d);
    printf("long double occupa %d bytes\n\n", dim_ld);

    // Valori massimi definiti in <float.h>, stampati in notazione scientifica
    printf("Valore massimo per float (%%e):        %e\n", FLT_MAX);
    printf("Valore massimo per double (%%le):      %le\n", DBL_MAX);
    printf("Valore massimo per long double (%%Le): %Le\n\n", LDBL_MAX);

    // Confronto precisione: calcola sqrt(2) * 10^4 con 50 cifre decimali
    float ris1 = sqrtf(2.0f) * powf(10.0f, 4.0f);       // Funzioni per float (~6 cifre precise)
    double ris2 = sqrt(2.0) * pow(10.0, 4.0);           // Funzioni per double (~15 cifre precise)
    long double ris3 = sqrtl(2.0L) * powl(10.0L, 4.0L); // Funzioni per long double (~18 cifre precise)

    printf("Livelli di precisione per sqrt(2) * 10^4 (50 decimali):\n");
    printf("float       (%%.50f):  %.50f\n", ris1);
    printf("double      (%%.50lf): %.50lf\n", ris2);
    printf("long double (%%.50Lf): %.50Lf\n\n", ris3);

    // =========================================================================
    // 6. ASSEGNAMENTO CON NOTAZIONE SCIENTIFICA
    // =========================================================================
    printf("=== 6. NOTAZIONE SCIENTIFICA ===\n");

    // Esempio: 50.6 = 506*10^-1 = 5.06*10^1 = 0.506*10^2 (il punto "fluttua")
    float ns_a = 4.466e1f;    // 4.466 * 10^1  = 44.66
    float ns_b = 2.32678e2f;  // 2.32678 * 10^2 = 232.678
    float ns_c = 712e-3f;     // 712 * 10^-3   = 0.712
    float ns_d = 1.2312e2f;   // 1.2312 * 10^2 = 123.12
    float ns_e = 4.54e-1f;    // 4.54 * 10^-1  = 0.454

    printf("ns_a (4.466e1):   %f\n", ns_a);
    printf("ns_b (2.32678e2): %f\n", ns_b);
    printf("ns_c (712e-3):    %f\n", ns_c);
    printf("ns_d (1.2312e2):  %f\n", ns_d);
    printf("ns_e (4.54e-1):   %f\n\n", ns_e);

    // =========================================================================
    // 7. CONVERSIONI DI TIPO IMPLICITE (ASSEGNAMENTO, LETTERALI, ESPRESSIONI)
    // =========================================================================
    printf("=== 7. CONVERSIONI IMPLICITE ===\n");

    // A) Promozione e retrocessione in assegnamento (=)
    int x_imp = 3;
    float y_imp = x_imp;    // PROMOZIONE implicita: int (3) -> float (3.000000)

    float a_imp = 3.275f;
    int b_imp = a_imp;      // RETROCESSIONE implicita: float (3.275) -> int (3, perde .275!)

    printf("Promozione int->float: x_imp=%d -> y_imp=%f\n", x_imp, y_imp);
    printf("Retrocessione float->int: a_imp=%.3f -> b_imp=%d (parte decimale persa!)\n", a_imp, b_imp);

    // B) Comportamento dei letterali numerici (testabile con gcc -Wconversion)
    float f_double_lit = 3.275;  // 3.275 è double -> retrocesso a float!
    float f_float_lit  = 3.275f; // Suffisso 'f': è già float -> NESSUNA conversione
    float f_int_lit    = 3;      // 3 è int -> promosso a float!
    float f_zero_dbl   = 3.0;    // 3.0 è double -> retrocesso a float!
    float f_zero_flt   = 3.0f;   // 3.0f è float -> NESSUNA conversione
    printf("Letterali: %.3f, %.3f, %.1f, %.1f, %.1f\n\n",
           f_double_lit, f_float_lit, f_int_lit, f_zero_dbl, f_zero_flt);

    // C) Espressione aritmetica con tipi misti (esempio passo-passo delle slide)
    int ex_x = 5, ex_y = 7;
    float ex_r = 5.1f;
    double ex_z = 7.1;

    /* Passaggi eseguiti automaticamente dal C per int ex_k = (ex_x + ex_y) / ex_r - ex_z:
       1. ex_x + ex_y = 5 + 7 = 12 (int)
       2. 12 (int) promosso a 12.0 (float) per la divisione con ex_r (float)
       3. 12.0 / 5.1 = 2.352941... (float)
       4. 2.352941 (float) promosso a double per la sottrazione con ex_z (double)
       5. 2.352941 - 7.1 = -4.747058... (double)
       6. -4.747058 (double) retrocesso a -4 (int) per l'assegnamento a ex_k */
    int ex_k = (ex_x + ex_y) / ex_r - ex_z;
    printf("Espressione mista (5+7)/5.1f - 7.1 assegnata a int: ex_k = %d\n\n", ex_k);

    // =========================================================================
    // 8. CONVERSIONI ESPLICITE (CASTING) E PRECEDENZA TRA OPERATORI
    // =========================================================================
    printf("=== 8. CONVERSIONI ESPLICITE (CAST) E PRECEDENZA ===\n");

    // Esempio 1: Calcolo della media tra due interi
    int m_x = 30, m_y = 25;

    // SENZA cast: (30+25)=55 (int) -> 55/2=27 (divisione intera!) -> promosso a 27.0 (float)
    float media_errata = (m_x + m_y) / 2;

    // CON cast: (30+25)=55 -> cast a 55.0 (float) -> 2 promosso a 2.0 (float) -> 55.0/2.0 = 27.5
    float media_corretta = (float)(m_x + m_y) / 2;

    printf("Media di 30 e 25 SENZA cast: %.2f (errata per divisione intera)\n", media_errata);
    printf("Media di 30 e 25 CON cast:   %.2f (corretta)\n\n", media_corretta);

    // Esempio 2: Precedenza del cast rispetto agli operatori aritmetici
    int d_a = 110, d_b = 33;

    // Divisione intera (3), poi promozione implicita a double (3.000000)
    double r1 = d_a / d_b;

    // Il cast agisce PRIMA su d_a (110.0), poi d_b diventa 33.0 -> divisione reale (3.333333)
    double r2 = (double)d_a / d_b;

    // Le parentesi forzano PRIMA la divisione intera (3), poi il cast lo trasforma in 3.000000
    double r3 = (double)(d_a / d_b);

    printf("110 / 33 senza cast:          r1 = %f\n", r1);
    printf("(double)110 / 33:             r2 = %f\n", r2);
    printf("(double)(110 / 33):           r3 = %f (cast eseguito troppo tardi!)\n\n", r3);

    // Esempio 3: Precedenza in espressioni con più operatori (a=5, b=2, c=3)
    int p_a = 5, p_b = 2, p_c = 3;

    // 1. (5/2) = 2 (int) -> 2. cast a 2.0 (double) -> 3. p_c promosso a 3.0 -> 2.0 * 3.0 = 6.0
    double p_r1 = (double)(p_a / p_b) * p_c;

    // 1. Cast su tutti (5.0, 2.0, 3.0) -> 2. 5.0 / 2.0 = 2.5 -> 3. 2.5 * 3.0 = 7.5
    double p_r2 = (double)p_a / (double)p_b * (double)p_c;

    printf("(double)(5 / 2) * 3:                  p_r1 = %f\n", p_r1);
    printf("(double)5 / (double)2 * (double)3:    p_r2 = %f\n\n", p_r2);

    // =========================================================================
    // 9. INPUT DA TASTIERA (scanf): NOTAZIONE SCIENTIFICA E FUNZIONI
    // =========================================================================
    printf("=== 9. INPUT DA TASTIERA (scanf) ===\n");

    // A) Lettura di un float e stampa in notazione scientifica (%e)
    float val_sci;
    printf("Inserisci un numero decimale (es. 1250.5): ");
    scanf("%f", &val_sci);
    printf("Valore in notazione scientifica (%%e): %e\n\n", val_sci);

    // B) Conversione implicita nella chiamata di una funzione
    // Esempio dalle slide: inserendo 3.25 -> retrocesso a 3 (int) nel parametro x di fattoriale_int;
    // il risultato 6 (int) viene promosso a 6.000000 (float) nell'assegnamento a ris_fatt.
    float arg_float, ris_fatt;
    printf("Inserisci un valore float per il fattoriale (es. 3.25, verra' troncato a int): ");
    scanf("%f", &arg_float);
    ris_fatt = fattoriale_int(arg_float);
    printf("Risultato di fattoriale_int(%.2f) salvato in float: %f\n", arg_float, ris_fatt);

    return 0;
}