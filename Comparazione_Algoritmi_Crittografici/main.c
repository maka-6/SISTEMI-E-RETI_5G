/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Comparazione tra cifrario di Cesare e cifrario di Vigenere.
 *              Il programma legge un testo da text.txt, lo cifra con i due
 *              algoritmi, ne confronta le statistiche e i tempi di esecuzione
 *              e mostra tutto in una finestra grafica (libreria raylib).
 *              Alla chiusura salva i risultati in output.txt.
 *
 * Organizzazione dei file:
 *   main.c      punto di partenza: legge il file, avvia la finestra, scrive l'output
 *   app.c/h     stato del programma e collegamento tra i moduli
 *   caesar.c/h  cifrario di Cesare (algoritmo + scheda con il disco cifrante)
 *   vigenere.c/h cifrario di Vigenere (algoritmo + scheda con la tabula recta)
 *   stats.c/h   frequenze, indice di coincidenza, chi-quadro (calcolo + scheda)
 *   widgets.c/h pulsanti e piccole funzioni grafiche comuni
 *
 * main.c non calcola e non disegna: prende il testo, lo passa ad app
 * e alla fine scrive su file i risultati prodotti dagli algoritmi.
*/

#include <stdio.h>
#include "raylib.h"

#include "app.h"

// L'unica istanza dello stato del programma (dichiarata extern in app.h).
App app;

#define INPUT_FILE  "text.txt"
#define OUTPUT_FILE "output.txt"
#define LINE_WIDTH  60   // lettere per riga nel file di output


// ---------- Lettura e scrittura dei file ----------

// Copia il contenuto del file in raw_text. Se il file non esiste raw_text resta vuoto.
static void read_text_file(const char *file_name, char *raw_text, int max){

    int n = 0;
    FILE *f = fopen(file_name, "r");

    if (f != NULL) {
        int c = fgetc(f);
        while (c != EOF && n < max - 1) {
            raw_text[n] = (char)c;
            n++;
            c = fgetc(f);
        }
        fclose(f);
    }

    raw_text[n] = '\0';
}

// Scrive n lettere nel file, andando a capo ogni LINE_WIDTH lettere.
static void write_letters(FILE *f, const char *letters, int n){

    for (int i = 0; i < n; i++) {
        fputc(letters[i], f);
        if ((i + 1) % LINE_WIDTH == 0) {
            fputc('\n', f);
        }
    }
    fputc('\n', f);
}

// Scrive "SI" o "NO" per il controllo di decifratura.
static void write_check(FILE *f, int ok){

    if (ok) {
        fprintf(f, "Verifica decifratura: SI (si riottiene il testo in chiaro)\n");
    } else {
        fprintf(f, "Verifica decifratura: NO (errore nell'algoritmo)\n");
    }
}

// Salva i risultati calcolati dagli algoritmi: testi cifrati, chiavi, tempi, statistiche.
static void write_output_file(const char *file_name){

    FILE *f = fopen(file_name, "w");
    if (f == NULL) {
        printf("Impossibile scrivere %s\n", file_name);
        return;
    }

    fprintf(f, "TESTO IN CHIARO (%d lettere)\n", app.text_len);
    fprintf(f, "Indice di coincidenza: %.4f\n", app.stats_plain.ic);
    write_letters(f, app.plain, app.text_len);

    fprintf(f, "\nCIFRARIO DI CESARE (k = %d)\n", app.shift);
    fprintf(f, "Tempo medio di cifratura: %.2f us\n", app.time_caesar_us);
    fprintf(f, "Indice di coincidenza: %.4f\n", app.stats_caesar.ic);
    write_check(f, app.caesar_decrypt_ok);
    write_letters(f, app.cipher_caesar, app.text_len);

    fprintf(f, "\nCIFRARIO DI VIGENERE (chiave = %s)\n", app.vig_key);
    if (app.vig_has_key) {
        fprintf(f, "Tempo medio di cifratura: %.2f us\n", app.time_vig_us);
        fprintf(f, "Indice di coincidenza: %.4f\n", app.stats_vig.ic);
        write_check(f, app.vig_decrypt_ok);
        write_letters(f, app.cipher_vig, app.text_len);
    } else {
        fprintf(f, "Nessuna chiave inserita, testo non cifrato.\n");
    }

    fclose(f);
}


// ---------- Programma principale ----------

int main(void){

    static char raw_text[MAX_TEXT];   // static: 64 KB sono troppi per lo stack

    read_text_file(INPUT_FILE, raw_text, MAX_TEXT);

    InitWindow(WINDOW_W, WINDOW_H, "Comparazione algoritmi crittografici");
    SetTargetFPS(60);

    app_init(raw_text);

    // ciclo principale: aggiorna lo stato e ridisegna, 60 volte al secondo
    while (!WindowShouldClose()) {
        app_update(GetFrameTime());

        BeginDrawing();
        app_draw();
        EndDrawing();
    }

    CloseWindow();

    // alla chiusura salva i risultati con le ultime chiavi scelte
    write_output_file(OUTPUT_FILE);

    return 0;
}
