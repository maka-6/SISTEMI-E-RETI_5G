/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Cifrario di Vigenere. Contiene l'algoritmo (cifra e decifra),
 *              il ricalcolo dei risultati e la scheda con la tabula recta
 *              e l'animazione passo passo.
*/

#include <stdio.h>
#include <string.h>
#include "raylib.h"

#include "vigenere.h"
#include "app.h"
#include "widgets.h"


// ---------- 1) Algoritmo ----------

// Nella tabula recta la riga r e' l'alfabeto spostato di r posti (un Cesare con k = r).
char vigenere_tabula(int row, int col){

    return (char)('A' + (row + col) % 26);
}

VigStep vigenere_step(const char *in, int i, const char *key, int key_len){

    VigStep s;
    s.pos    = i;
    s.plain  = in[i];
    s.key    = key[i % key_len];   // la chiave si ripete: dopo l'ultima lettera si riparte dalla prima
    s.row    = s.key - 'A';
    s.col    = s.plain - 'A';
    s.cipher = vigenere_tabula(s.row, s.col);
    return s;
}

void vigenere_encrypt(const char *in, char *out, int n, const char *key, int key_len){

    for (int i = 0; i < n; i++) {
        int p = in[i] - 'A';             // lettera in chiaro  (0..25)
        int k = key[i % key_len] - 'A';  // lettera di chiave  (0..25)
        out[i] = (char)('A' + (p + k) % 26);
    }
    out[n] = '\0';
}

void vigenere_decrypt(const char *in, char *out, int n, const char *key, int key_len){

    for (int i = 0; i < n; i++) {
        int c = in[i] - 'A';             // lettera cifrata    (0..25)
        int k = key[i % key_len] - 'A';  // lettera di chiave  (0..25)
        out[i] = (char)('A' + (c - k + 26) % 26);   // +26 per non andare sotto zero
    }
    out[n] = '\0';
}


// ---------- 2) Stato e calcolo ----------

// Velocita' dell'animazione, in passi al secondo. vig_speed_index sceglie una di queste.
#define NUM_SPEEDS 6
static const int SPEEDS[NUM_SPEEDS] = { 2, 5, 10, 30, 100, 300 };

void vigenere_init(void){

    strcpy(app.vig_key, "LIMONE");
    app.vig_key_len     = (int)strlen(app.vig_key);
    app.vig_speed_index = 2;   // 10 passi al secondo
}

void vigenere_recalculate(int reps){

    // senza chiave non si puo' cifrare
    app.vig_has_key = (app.vig_key_len > 0);
    if (!app.vig_has_key) {
        return;
    }

    // cifratura e statistiche del testo cifrato
    vigenere_encrypt(app.plain, app.cipher_vig, app.text_len, app.vig_key, app.vig_key_len);
    stats_compute(app.cipher_vig, app.text_len, &app.stats_vig);

    // verifica: decifrando il cifrato si deve riottenere il testo in chiaro
    static char check[MAX_TEXT];
    vigenere_decrypt(app.cipher_vig, check, app.text_len, app.vig_key, app.vig_key_len);
    app.vig_decrypt_ok = (strcmp(check, app.plain) == 0);

    // tempo medio: si ripete la cifratura reps volte e si divide il tempo totale
    double start = GetTime();
    for (int r = 0; r < reps; r++) {
        vigenere_encrypt(app.plain, app.cipher_vig, app.text_len, app.vig_key, app.vig_key_len);
    }
    app.time_vig_us = (GetTime() - start) / reps * 1000000.0;   // secondi -> microsecondi
}

void vigenere_update_animation(float dt){

    if (app.tab != TAB_VIGENERE) {
        return;
    }

    // barra spaziatrice = play/pausa (se non si sta scrivendo la chiave)
    if (!app.key_box_active && IsKeyPressed(KEY_SPACE)) {
        app.vig_playing = !app.vig_playing;
    }

    if (!app.vig_playing || !app.vig_has_key) {
        return;
    }

    // ogni seconds_per_step secondi si avanza di una lettera
    float seconds_per_step = 1.0f / (float)SPEEDS[app.vig_speed_index];
    app.vig_timer += dt;

    // while e non if: a velocita' alta in un solo frame possono servire piu' passi
    while (app.vig_timer >= seconds_per_step) {
        app.vig_timer -= seconds_per_step;

        if (app.vig_step < app.text_len - 1) {
            app.vig_step++;
        } else {
            // fine del testo: l'animazione si ferma
            app.vig_playing = 0;
            app.vig_timer = 0.0f;
            break;
        }
    }
}


// ---------- 3) Interfaccia ----------

// Tabula recta
#define TABULA_X  60
#define TABULA_Y  170
#define CELL      22   // lato di una cella in pixel

// Pannello di destra
#define PANEL_X   660
#define PANEL_Y   130

// Legge i tasti premuti mentre la casella della chiave e' attiva.
static void read_key_typing(void){

    int changed = 0;

    // GetCharPressed() restituisce un carattere alla volta (0 = nessun altro carattere)
    int c = GetCharPressed();
    while (c > 0) {
        if (c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A';   // la chiave e' sempre maiuscola
        }
        if (c >= 'A' && c <= 'Z' && app.vig_key_len < MAX_KEY) {
            app.vig_key[app.vig_key_len] = (char)c;
            app.vig_key_len++;
            app.vig_key[app.vig_key_len] = '\0';
            changed = 1;
        }
        c = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && app.vig_key_len > 0) {
        app.vig_key_len--;
        app.vig_key[app.vig_key_len] = '\0';
        changed = 1;
    }

    if (changed) {
        app.vig_step = 0;   // con una chiave nuova l'animazione riparte dall'inizio
        app_recalculate();
    }
}

// Barra in alto: casella della chiave (disegno + scrittura).
void vigenere_draw_key_box(void){

    DrawText("Chiave Vigenere:", 330, 70, 18, DARKGRAY);

    Rectangle box = { 500, 60, 220, 34 };

    // click dentro la casella = si inizia a scrivere, click fuori = si smette
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        app.key_box_active = CheckCollisionPointRec(GetMousePosition(), box);
    }

    Color border = GRAY;
    if (app.key_box_active) {
        border = BLUE;
    }

    DrawRectangleRec(box, WHITE);
    DrawRectangleLinesEx(box, 2, border);
    DrawText(app.vig_key, 508, 66, 22, BLACK);

    if (app.key_box_active) {
        // cursore lampeggiante: visibile mezzo secondo si', mezzo secondo no
        if ((int)(GetTime() * 2) % 2 == 0) {
            DrawText("|", 510 + MeasureText(app.vig_key, 22), 65, 22, BLACK);
        }
        read_key_typing();
    }
}

// Disegna la tabula recta 26x26, evidenziando la riga e la colonna del passo corrente.
static void draw_tabula(int hi_row, int hi_col){

    for (int r = 0; r < 26; r++) {
        for (int c = 0; c < 26; c++) {
            float cell_x = TABULA_X + c * CELL;
            float cell_y = TABULA_Y + r * CELL;

            int is_current = (r == hi_row && c == hi_col);
            int in_line    = (r == hi_row || c == hi_col);

            Color background = WHITE;
            Color letter     = DARKGRAY;
            if (in_line) {
                background = COL_ROWCOL;   // riga e colonna in giallo
            }
            if (is_current) {
                background = COL_CELL;     // incrocio in rosso = lettera cifrata
                letter     = WHITE;
            }

            DrawRectangle((int)cell_x, (int)cell_y, CELL, CELL, background);
            draw_char_centered(vigenere_tabula(r, c),
                               cell_x + CELL / 2.0f, cell_y + CELL / 2.0f, 14, letter);
        }
    }
    DrawRectangleLines(TABULA_X, TABULA_Y, 26 * CELL, 26 * CELL, GRAY);

    // intestazioni: sopra le lettere in chiaro (colonne), a sinistra le lettere di chiave (righe)
    for (int i = 0; i < 26; i++) {
        char letter = (char)('A' + i);

        Color col_color = DARKBLUE;
        Color row_color = DARKGREEN;
        if (i == hi_col) col_color = RED;
        if (i == hi_row) row_color = RED;

        draw_char_centered(letter, TABULA_X + i * CELL + CELL / 2.0f, TABULA_Y - 12, 14, col_color);
        draw_char_centered(letter, TABULA_X - 14, TABULA_Y + i * CELL + CELL / 2.0f, 14, row_color);
    }
    DrawText("colonna = chiaro", TABULA_X, TABULA_Y - 38, 16, COL_PLAIN);
    DrawText("riga = chiave", TABULA_X + 26 * CELL - 130, TABULA_Y - 38, 16, DARKGREEN);
}

// Due righe di pulsanti: scorrimento dei passi e velocita'.
static void draw_controls(int x, int y){

    float row1 = y + 115;
    float row2 = y + 160;

    // ---------- riga 1: Play/Pausa, indietro, avanti, +10, Fine, Reset ----------
    const char *play_label = "Play";
    if (app.vig_playing) {
        play_label = "Pausa";
    }
    if (button(x, row1, 100, 36, play_label, DARKGREEN)) {
        // se si preme Play a fine testo si riparte dall'inizio
        if (!app.vig_playing && app.vig_step >= app.text_len - 1) {
            app.vig_step = 0;
        }
        app.vig_playing = !app.vig_playing;
    }
    if (button(x + 110, row1, 46, 36, "<", GRAY)) {
        if (app.vig_step > 0) app.vig_step--;
        app.vig_playing = 0;
    }
    if (button(x + 164, row1, 46, 36, ">", GRAY)) {
        if (app.vig_step < app.text_len - 1) app.vig_step++;
        app.vig_playing = 0;
    }
    if (button(x + 218, row1, 60, 36, "+10", GRAY)) {
        app.vig_step = app.vig_step + 10;
        if (app.vig_step > app.text_len - 1) app.vig_step = app.text_len - 1;
        app.vig_playing = 0;
    }
    if (button(x + 286, row1, 60, 36, "Fine", GRAY)) {
        app.vig_step = app.text_len - 1;
        app.vig_playing = 0;
    }
    if (button(x + 354, row1, 70, 36, "Reset", GRAY)) {
        app.vig_step = 0;
        app.vig_playing = 0;
    }

    // ---------- riga 2: velocita' ----------
    if (button(x, row2, 70, 32, "Vel -", GRAY)) {
        if (app.vig_speed_index > 0) app.vig_speed_index--;
    }
    if (button(x + 300, row2, 70, 32, "Vel +", GRAY)) {
        if (app.vig_speed_index < NUM_SPEEDS - 1) app.vig_speed_index++;
    }

    char text[32];
    snprintf(text, sizeof(text), "%d passi/s", SPEEDS[app.vig_speed_index]);
    draw_text_centered(text, x + 185, row2 + 16, 20, BLACK);
}

// Lettera in chiaro, di chiave e cifrata del passo corrente.
static void draw_step_info(int x, int y, VigStep s){

    char text[96];

    snprintf(text, sizeof(text), "Passo %d / %d", s.pos + 1, app.text_len);
    DrawText(text, x, y + 215, 22, BLACK);

    snprintf(text, sizeof(text), "P = %c   (colonna %d)", s.plain, s.col);
    DrawText(text, x, y + 247, 20, COL_PLAIN);

    snprintf(text, sizeof(text), "K = %c   (riga %d)", s.key, s.row);
    DrawText(text, x, y + 273, 20, DARKGREEN);

    snprintf(text, sizeof(text), "C = %c   (incrocio riga/colonna)", s.cipher);
    DrawText(text, x, y + 299, 20, RED);
}

// Pannello di destra: formula, comandi, passo corrente, tempo medio e verifica.
static void draw_panel(int x, int y){

    DrawText("Cifrario di Vigenere", x, y, 28, COL_PLAIN);

    if (!app.vig_has_key) {
        DrawText("Inserisci almeno una lettera nella chiave.", x, y + 60, 20, RED);
        return;
    }

    DrawText("Cifratura:   C = (P + K) mod 26",     x, y + 48, 22, BLACK);
    DrawText("La chiave si ripete lungo il testo.", x, y + 80, 18, DARKGRAY);

    draw_controls(x, y);

    VigStep current = vigenere_step(app.plain, app.vig_step, app.vig_key, app.vig_key_len);
    draw_step_info(x, y, current);

    // tempo medio: si aggiorna a ogni cambio di chiave
    draw_time_box(x, y + 350, app.time_vig_us, app.text_len);
    draw_decrypt_check(x, y + 472, app.vig_decrypt_ok);

    DrawText("Spazio = play/pausa", x, y + 510, 16, GRAY);
}

void vigenere_draw_tab(void){

    // riga e colonna da evidenziare (-1 = nessuna, se la chiave e' vuota)
    int row = -1;
    int col = -1;
    if (app.vig_has_key) {
        VigStep s = vigenere_step(app.plain, app.vig_step, app.vig_key, app.vig_key_len);
        row = s.row;
        col = s.col;
    }

    draw_tabula(row, col);
    draw_panel(PANEL_X, PANEL_Y);
}
