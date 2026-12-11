/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Collega i vari moduli: prepara il testo, rifa' i calcoli
 *              quando cambia una chiave e sceglie quale scheda disegnare.
*/

#include <stdio.h>
#include "raylib.h"

#include "app.h"
#include "caesar.h"
#include "vigenere.h"
#include "stats.h"
#include "widgets.h"

// Quante volte si ripete ogni cifratura per misurarne il tempo medio.
// Una sola cifratura e' troppo veloce per essere misurata con precisione.
#define TIMING_REPS 100

// Testo usato se text.txt manca o contiene meno di 2 lettere.
static const char DEFAULT_TEXT[] =
    "Nel mezzo di una sera di dicembre gli studenti della quinta stavano "
    "ancora in laboratorio a provare i loro programmi. Il professore aveva "
    "chiesto di confrontare due cifrari antichi e di capire quale dei due "
    "nasconde meglio il messaggio originale. Con il cifrario di Cesare ogni "
    "lettera viene sempre sostituita con la stessa, quindi basta contare "
    "quante volte compare ogni simbolo per indovinare la chiave. Con il "
    "cifrario di Vigenere invece la stessa lettera puo diventare ogni volta "
    "una lettera diversa e le frequenze si appiattiscono.";


// ---------- 1) Preparazione del testo ----------

/*
 * Copia in app.plain solo le lettere di raw_text, portate in maiuscolo.
 * Spazi, punteggiatura, numeri e lettere accentate vengono scartati:
 * i due cifrari lavorano solo sull'alfabeto di 26 lettere.
*/
static void normalize_text(const char *raw_text){

    int i = 0;
    app.text_len = 0;

    while (raw_text[i] != '\0' && app.text_len < MAX_TEXT - 1) {
        char c = raw_text[i];

        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        if (c >= 'A' && c <= 'Z') {
            app.plain[app.text_len] = c;
            app.text_len++;
        }
        i++;
    }

    app.plain[app.text_len] = '\0';
}


// ---------- 2) Stato e calcolo ----------

void app_init(const char *raw_text){

    normalize_text(raw_text);

    // le statistiche (indice di coincidenza) hanno bisogno di almeno 2 lettere
    if (app.text_len < 2) {
        normalize_text(DEFAULT_TEXT);
    }

    caesar_init();
    vigenere_init();
    app.tab = TAB_CAESAR;

    app_recalculate();
}

void app_recalculate(void){

    stats_compute(app.plain, app.text_len, &app.stats_plain);

    caesar_recalculate(TIMING_REPS);
    vigenere_recalculate(TIMING_REPS);

    // l'animazione di Vigenere non deve uscire dal testo
    if (app.vig_step >= app.text_len) {
        app.vig_step = 0;
    }
}

void app_update(float dt){

    // tasti 1, 2, 3 per cambiare scheda (non mentre si scrive la chiave)
    if (!app.key_box_active) {
        if (IsKeyPressed(KEY_ONE))   app.tab = TAB_CAESAR;
        if (IsKeyPressed(KEY_TWO))   app.tab = TAB_VIGENERE;
        if (IsKeyPressed(KEY_THREE)) app.tab = TAB_STATS;
    }

    caesar_update_animation(dt);
    vigenere_update_animation(dt);
}


// ---------- 3) Interfaccia ----------

// Pulsante di una scheda: blu se e' quella aperta, grigio altrimenti.
static void tab_button(float x, const char *label, Tab tab){

    Color color = GRAY;
    if (app.tab == tab) {
        color = DARKBLUE;
    }

    if (button(x, 10, 170, 36, label, color)) {
        app.tab = tab;
    }
}

// Barra in alto, uguale in tutte le schede: tab, chiavi dei due cifrari, numero di lettere.
static void draw_top_bar(void){

    tab_button(20,  "1  Cesare",      TAB_CAESAR);
    tab_button(200, "2  Vigenere",    TAB_VIGENERE);
    tab_button(380, "3  Statistiche", TAB_STATS);

    char text[48];
    snprintf(text, sizeof(text), "Testo: %d lettere", app.text_len);
    DrawText(text, WINDOW_W - 220, 20, 20, DARKGRAY);

    caesar_draw_key_box();
    vigenere_draw_key_box();

    DrawLine(0, 104, WINDOW_W, 104, LIGHTGRAY);
}

void app_draw(void){

    ClearBackground(RAYWHITE);

    draw_top_bar();

    if (app.tab == TAB_CAESAR) {
        caesar_draw_tab();
    } else if (app.tab == TAB_VIGENERE) {
        vigenere_draw_tab();
    } else {
        stats_draw_tab();
    }
}
