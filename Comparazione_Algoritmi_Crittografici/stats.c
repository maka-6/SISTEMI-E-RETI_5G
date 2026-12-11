/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Statistiche sul testo (calcolo) e scheda con i tre istogrammi
 *              a confronto: testo in chiaro, cifrato di Cesare, cifrato di Vigenere.
*/

#include <stdio.h>
#include <string.h>
#include "raylib.h"

#include "stats.h"
#include "app.h"
#include "widgets.h"


// ---------- 1) Calcolo ----------

// J, K, W, X, Y valgono 0: in italiano compaiono solo in parole straniere.
const double ITALIAN_FREQ[26] = {
    11.74, 0.92, 4.50, 3.73, 11.79, 0.95, 1.64, 1.54, 11.28, 0.00, 0.00, 6.51, 2.51,
     6.88, 9.83, 3.05, 0.51, 6.37, 4.98, 5.62, 3.01, 2.10, 0.00, 0.00, 0.00, 0.49
};

/*
 * Indice di coincidenza (IC): probabilita' che due lettere prese a caso
 * dal testo siano uguali.
 *      IC = somma( n_i * (n_i - 1) ) / ( N * (N - 1) )
 * Italiano ~ 0.075, testo casuale ~ 1/26 = 0.038.
 * Cesare NON cambia l'IC (sposta solo le lettere), Vigenere lo abbassa.
 *
 * Chi-quadro: quanto le frequenze osservate si allontanano da quelle attese.
 *      chi2 = somma( (osservato - atteso)^2 / atteso )
 * Piu' e' basso, piu' il testo "sembra" italiano.
*/
void stats_compute(const char *s, int n, Stats *st){

    memset(st, 0, sizeof(Stats));   // azzera tutti i campi
    st->total = n;
    if (n < 2) {
        return;
    }

    // conteggio delle lettere: 'A' va in count[0], 'B' in count[1], ...
    for (int i = 0; i < n; i++) {
        st->count[s[i] - 'A']++;
    }

    double ic_sum = 0.0;
    double chi2   = 0.0;

    for (int i = 0; i < 26; i++) {
        st->freq[i] = 100.0 * st->count[i] / n;
        ic_sum += (double)st->count[i] * (st->count[i] - 1);

        // le lettere con frequenza attesa 0 si saltano (si dividerebbe per zero)
        if (ITALIAN_FREQ[i] > 0.0) {
            double expected   = n * ITALIAN_FREQ[i] / 100.0;
            double difference = st->count[i] - expected;
            chi2 += difference * difference / expected;
        }
    }

    st->ic   = ic_sum / ((double)n * (n - 1));
    st->chi2 = chi2;
}


// ---------- 2) Interfaccia ----------

/*
 * Istogramma delle 26 lettere.
 * I trattini rossi sono le frequenze attese in italiano.
 * ref_shift sposta i trattini: per Cesare vale k, cosi' seguono le barre traslate.
*/
static void draw_chart(int x, int y, int w, int h, const char *title,
                       const Stats *st, Color bar_color, int ref_shift){

    DrawRectangle(x, y, w, h, COL_PANEL_BG);
    DrawRectangleLines(x, y, w, h, GRAY);
    DrawText(title, x + 8, y + 6, 18, DARKGRAY);

    // scala verticale: almeno 14%, oppure la barra piu' alta se la supera
    double max_value = 14.0;
    for (int i = 0; i < 26; i++) {
        if (st->freq[i] > max_value) {
            max_value = st->freq[i];
        }
    }

    int   top      = y + 32;
    int   bottom   = y + h - 22;
    int   height   = bottom - top;
    float bar_slot = (float)(w - 20) / 26.0f;   // larghezza riservata a ogni lettera

    for (int i = 0; i < 26; i++) {
        float bar_x = x + 10 + i * bar_slot;

        // barra della frequenza osservata
        float bar_h = (float)(st->freq[i] / max_value * height);
        DrawRectangle((int)bar_x + 2, (int)(bottom - bar_h), (int)bar_slot - 4, (int)bar_h, bar_color);

        // trattino rosso della frequenza attesa (eventualmente traslata di ref_shift)
        int   ref_index = ((i - ref_shift) % 26 + 26) % 26;
        float ref_y = (float)(bottom - ITALIAN_FREQ[ref_index] / max_value * height);
        DrawRectangle((int)bar_x, (int)ref_y - 1, (int)bar_slot, 3, RED);

        // lettera sotto la barra e percentuale sopra (solo se non troppo piccola)
        draw_char_centered((char)('A' + i), bar_x + bar_slot / 2, bottom + 12, 14, DARKGRAY);
        if (st->freq[i] >= 0.5) {
            char value[8];
            snprintf(value, sizeof(value), "%.1f", st->freq[i]);
            DrawText(value, (int)bar_x + 1, (int)(bottom - bar_h) - 12, 10, BLACK);
        }
    }
}

// Nome del testo + IC + chi-quadro. Ritorna la y da cui disegnare il blocco successivo.
static int draw_stat_block(int x, int y, const char *name, const Stats *st){

    char text[96];

    DrawText(name, x, y, 20, BLACK);
    y += 26;

    snprintf(text, sizeof(text), "Indice di coincidenza: %.4f", st->ic);
    DrawText(text, x + 10, y, 18, DARKGRAY);
    y += 24;

    snprintf(text, sizeof(text), "Chi-quadro vs italiano: %.1f", st->chi2);
    DrawText(text, x + 10, y, 18, DARKGRAY);
    y += 36;

    return y;
}

// I tre istogrammi uno sotto l'altro.
static void draw_charts(void){

    char title[64];

    draw_chart(20, 115, 860, 215, "Testo in chiaro", &app.stats_plain, COL_PLAIN, 0);

    snprintf(title, sizeof(title), "Cesare (k = %d)", app.shift);
    draw_chart(20, 337, 860, 215, title, &app.stats_caesar, ORANGE, app.shift);

    if (app.vig_has_key) {
        snprintf(title, sizeof(title), "Vigenere (chiave = %s)", app.vig_key);
        draw_chart(20, 559, 860, 215, title, &app.stats_vig, DARKGREEN, 0);
    } else {
        DrawRectangle(20, 559, 860, 215, COL_PANEL_BG);
        DrawText("Vigenere: inserisci una chiave", 40, 650, 22, RED);
    }
}

// Colonna di destra: legenda, indici, tempi e guida alla lettura.
static void draw_side_panel(void){

    int x = 910;
    int y = 120;
    char text[96];

    // legenda
    DrawText("Trattini rossi = frequenza attesa",       x, y,      16, RED);
    DrawText("in italiano (su Cesare: traslata di k)", x, y + 20, 16, RED);
    y += 56;

    // indici statistici
    y = draw_stat_block(x, y, "Testo in chiaro", &app.stats_plain);
    y = draw_stat_block(x, y, "Cesare",          &app.stats_caesar);
    if (app.vig_has_key) {
        y = draw_stat_block(x, y, "Vigenere", &app.stats_vig);
    }

    // tempi di esecuzione
    DrawText("Tempo medio per cifratura", x, y, 20, BLACK);
    y += 28;
    snprintf(text, sizeof(text), "Cesare  : %.2f us", app.time_caesar_us);
    DrawText(text, x + 10, y, 18, DARKGRAY);
    y += 24;
    if (app.vig_has_key) {
        snprintf(text, sizeof(text), "Vigenere: %.2f us", app.time_vig_us);
        DrawText(text, x + 10, y, 18, DARKGRAY);
    }
    y += 44;

    // guida alla lettura
    DrawText("Come leggere i grafici", x, y, 20, BLACK);
    y += 28;
    DrawText("Cesare: stessa forma, solo traslata.",    x + 10, y, 16, DARKGRAY); y += 22;
    DrawText("IC invariato -> attacco con frequenze.",  x + 10, y, 16, DARKGRAY); y += 22;
    DrawText("Vigenere: barre piu' uniformi,",          x + 10, y, 16, DARKGRAY); y += 22;
    DrawText("IC piu' basso (italiano ~0.075,",         x + 10, y, 16, DARKGRAY); y += 22;
    DrawText("testo casuale ~0.038).",                  x + 10, y, 16, DARKGRAY);
}

void stats_draw_tab(void){

    draw_charts();
    draw_side_panel();
}
