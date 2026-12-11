/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Cifrario di Cesare. Contiene l'algoritmo (cifra e decifra),
 *              il ricalcolo dei risultati e la scheda con il disco cifrante.
*/

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "raylib.h"

#include "caesar.h"
#include "app.h"
#include "widgets.h"


// ---------- 1) Algoritmo ----------

// Resto della divisione per 26, sempre positivo (in C  -3 % 26  vale -3, non 23).
static int mod26(int x){

    return ((x % 26) + 26) % 26;
}

char caesar_shift_char(char c, int shift){

    // 'A' -> 0, 'B' -> 1, ...  si sposta di shift e si torna a lettera
    return (char)('A' + mod26((c - 'A') + shift));
}

void caesar_encrypt(const char *in, char *out, int n, int shift){

    for (int i = 0; i < n; i++) {
        out[i] = caesar_shift_char(in[i], shift);
    }
    out[n] = '\0';
}

// Decifrare = cifrare spostando all'indietro:  P = (C - k) mod 26
void caesar_decrypt(const char *in, char *out, int n, int shift){

    caesar_encrypt(in, out, n, -shift);
}


// ---------- 2) Stato e calcolo ----------

void caesar_init(void){

    app.shift      = 7;
    app.shift_anim = 7.0f;
}

void caesar_recalculate(int reps){

    // cifratura e statistiche del testo cifrato
    caesar_encrypt(app.plain, app.cipher_caesar, app.text_len, app.shift);
    stats_compute(app.cipher_caesar, app.text_len, &app.stats_caesar);

    // verifica: decifrando il cifrato si deve riottenere il testo in chiaro
    static char check[MAX_TEXT];
    caesar_decrypt(app.cipher_caesar, check, app.text_len, app.shift);
    app.caesar_decrypt_ok = (strcmp(check, app.plain) == 0);

    // tempo medio: si ripete la cifratura reps volte e si divide il tempo totale
    double start = GetTime();   // secondi dall'avvio del programma
    for (int r = 0; r < reps; r++) {
        caesar_encrypt(app.plain, app.cipher_caesar, app.text_len, app.shift);
    }
    app.time_caesar_us = (GetTime() - start) / reps * 1000000.0;   // secondi -> microsecondi
}

// Fa avvicinare shift_anim a shift un po' alla volta, cosi' il disco gira in modo fluido.
void caesar_update_animation(float dt){

    float distance = (float)app.shift - app.shift_anim;

    // a ogni frame si percorre una parte della distanza che manca
    float fraction = 10.0f * dt;
    if (fraction > 1.0f) {
        fraction = 1.0f;
    }
    app.shift_anim += distance * fraction;

    // quando manca pochissimo si "aggancia" al valore esatto
    if (fabsf(distance) < 0.002f) {
        app.shift_anim = (float)app.shift;
    }
}

// Cambia la chiave di delta, restando tra 1 e 25 (con 0 o 26 il testo non cambierebbe).
static void change_shift(int delta){

    int new_shift = app.shift + delta;
    if (new_shift < 1 || new_shift > 25) {
        return;
    }

    app.shift = new_shift;
    app_recalculate();
}


// ---------- 3) Interfaccia ----------

// Geometria del disco cifrante, in pixel
static const Vector2 DISK_CENTER = { 340, 455 };

#define OUTER_RING_MIN   235   // anello esterno = lettere in chiaro (fermo)
#define OUTER_RING_MAX   290
#define INNER_RING_MIN   165   // anello interno = lettere cifrate (ruota di k)
#define INNER_RING_MAX   230
#define OUTER_LETTERS_R  262   // raggio a cui si scrivono le lettere
#define INNER_LETTERS_R  198

// Pannello di destra
#define PANEL_X          690
#define PANEL_Y          130

// Barra in alto: chiave k con i pulsanti - e + (oppure frecce sinistra/destra).
void caesar_draw_key_box(void){

    DrawText("Chiave Cesare:", 20, 70, 18, DARKGRAY);

    if (button(170, 60, 36, 34, "-", GRAY)) {
        change_shift(-1);
    }

    char text[8];
    snprintf(text, sizeof(text), "%d", app.shift);
    draw_text_centered(text, 232, 77, 22, BLACK);

    if (button(258, 60, 36, 34, "+", GRAY)) {
        change_shift(+1);
    }

    // le frecce valgono solo se non si sta scrivendo la chiave di Vigenere
    if (!app.key_box_active) {
        if (IsKeyPressed(KEY_LEFT))  change_shift(-1);
        if (IsKeyPressed(KEY_RIGHT)) change_shift(+1);
    }
}

// Ritorna la lettera (0..25) dell'anello esterno sotto il mouse, oppure -1 se il mouse e' fuori.
static int slot_under_mouse(void){

    Vector2 mouse = GetMousePosition();
    float dx = mouse.x - DISK_CENTER.x;
    float dy = mouse.y - DISK_CENTER.y;

    // distanza dal centro: deve cadere dentro l'anello esterno
    float distance = sqrtf(dx * dx + dy * dy);
    if (distance < OUTER_RING_MIN || distance > OUTER_RING_MAX) {
        return -1;
    }

    // angolo del mouse, contato partendo dall'alto come in ring_pos()
    float angle = atan2f(dy, dx) + PI / 2.0f;
    int slot = (int)roundf(angle / (2.0f * PI / 26.0f));
    return mod26(slot);
}

// I due anelli colorati e le righe che separano una lettera dall'altra.
static void draw_rings(void){

    Vector2 c = DISK_CENTER;

    DrawRing(c, OUTER_RING_MIN, OUTER_RING_MAX, 0, 360, 104, COL_RING_OUTER);
    DrawRing(c, INNER_RING_MIN, INNER_RING_MAX, 0, 360, 104, COL_RING_INNER);
    DrawRingLines(c, OUTER_RING_MIN, OUTER_RING_MAX, 0, 360, 104, GRAY);
    DrawRingLines(c, INNER_RING_MIN, INNER_RING_MAX, 0, 360, 104, GRAY);

    // le righe stanno mezzo posto prima di ogni lettera
    for (int i = 0; i < 26; i++) {
        float outer_edge = i - 0.5f;
        float inner_edge = i - 0.5f - app.shift_anim;   // l'anello interno e' ruotato

        DrawLineV(ring_pos(c, OUTER_RING_MIN, outer_edge),
                  ring_pos(c, OUTER_RING_MAX, outer_edge), GRAY);
        DrawLineV(ring_pos(c, INNER_RING_MIN, inner_edge),
                  ring_pos(c, INNER_RING_MAX, inner_edge), GRAY);
    }
}

// Evidenzia la lettera sotto il mouse e la lettera in cui viene cifrata.
static void draw_hover(int slot){

    Vector2 outer = ring_pos(DISK_CENTER, OUTER_LETTERS_R, (float)slot);
    Vector2 inner = ring_pos(DISK_CENTER, INNER_LETTERS_R,
                             (float)(slot + app.shift) - app.shift_anim);

    DrawLineV(outer, inner, RED);
    DrawCircleV(outer, 16, COL_HILITE);
    DrawCircleV(inner, 16, COL_HILITE);
}

static void draw_letters(void){

    for (int i = 0; i < 26; i++) {
        char letter = (char)('A' + i);

        // anello esterno: ogni lettera sta sempre al suo posto
        Vector2 outer = ring_pos(DISK_CENTER, OUTER_LETTERS_R, (float)i);
        draw_char_centered(letter, outer.x, outer.y, 24, COL_PLAIN);

        // anello interno: ruotato all'indietro di shift_anim posti,
        // cosi' sotto la lettera P compare la lettera P + k
        Vector2 inner = ring_pos(DISK_CENTER, INNER_LETTERS_R, (float)i - app.shift_anim);
        draw_char_centered(letter, inner.x, inner.y, 24, COL_CIPHER);
    }
}

// Scritte al centro del disco: la chiave e l'esempio della lettera sotto il mouse.
static void draw_disk_center_text(int hovered_slot){

    char text[32];

    snprintf(text, sizeof(text), "k = %d", app.shift);
    draw_text_centered(text, DISK_CENTER.x, DISK_CENTER.y - 20, 32, BLACK);

    if (hovered_slot >= 0) {
        char plain  = (char)('A' + hovered_slot);
        char cipher = caesar_shift_char(plain, app.shift);
        snprintf(text, sizeof(text), "%c -> %c", plain, cipher);
        draw_text_centered(text, DISK_CENTER.x, DISK_CENTER.y + 24, 30, RED);
    } else {
        draw_text_centered("passa il mouse", DISK_CENTER.x, DISK_CENTER.y + 24, 18, GRAY);
    }
}

// Pannello di destra: formule, legenda, tempo medio e verifica.
static void draw_panel(int x, int y){

    DrawText("Cifrario di Cesare", x, y, 28, COL_PLAIN);
    DrawText("Cifratura:   C = (P + k) mod 26", x, y + 48, 22, BLACK);
    DrawText("Decifratura: P = (C - k) mod 26", x, y + 80, 22, BLACK);

    DrawText("Anello esterno = lettera in chiaro (fermo)",    x, y + 128, 18, COL_PLAIN);
    DrawText("Anello interno = lettera cifrata (ruota di k)", x, y + 154, 18, COL_CIPHER);
    DrawText("Frecce sinistra/destra oppure +/- cambiano k",  x, y + 180, 18, GRAY);

    // tempo medio: si aggiorna a ogni cambio di chiave
    draw_time_box(x, y + 230, app.time_caesar_us, app.text_len);
    draw_decrypt_check(x, y + 352, app.caesar_decrypt_ok);

    DrawText("Ogni lettera viene sostituita SEMPRE con la stessa:", x, y + 400, 18, BLACK);
    DrawText("e' un cifrario monoalfabetico, quindi la forma",        x, y + 424, 18, BLACK);
    DrawText("dell'istogramma resta uguale (vedi scheda Statistiche).", x, y + 448, 18, BLACK);
}

void caesar_draw_tab(void){

    int hovered = slot_under_mouse();

    draw_rings();
    if (hovered >= 0) {
        draw_hover(hovered);   // prima delle lettere, cosi' resta sotto
    }
    draw_letters();
    draw_disk_center_text(hovered);

    draw_panel(PANEL_X, PANEL_Y);
}
