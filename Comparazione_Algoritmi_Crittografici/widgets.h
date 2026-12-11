/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Piccoli elementi grafici riusati da tutte le schede.
 *
 * Nota sull'interfaccia: raylib ridisegna tutta la finestra a ogni frame,
 * quindi un pulsante non e' un oggetto che "esiste": e' una funzione che
 * lo disegna e, nello stesso momento, controlla se e' stato cliccato.
*/

#ifndef WIDGETS_H
#define WIDGETS_H

#include "raylib.h"

// Colori usati in tutta l'interfaccia
#define COL_PLAIN        DARKBLUE                        // testo in chiaro
#define COL_CIPHER       ((Color){170,  90,   0, 255})   // testo cifrato (Cesare)
#define COL_HILITE       ((Color){255, 235, 120, 255})   // evidenziazione
#define COL_RING_OUTER   ((Color){200, 215, 240, 255})   // anello esterno del disco
#define COL_RING_INNER   ((Color){250, 225, 190, 255})   // anello interno del disco
#define COL_PANEL_BG     ((Color){245, 245, 245, 255})   // sfondo dei riquadri
#define COL_ROWCOL       ((Color){255, 243, 190, 255})   // riga/colonna nella tabula
#define COL_CELL         ((Color){220,  60,  60, 255})   // cella corrente nella tabula

// Pulsante con angolo in (x, y): lo disegna e ritorna 1 solo nel frame in cui viene cliccato.
int button(float x, float y, float w, float h, const char *label, Color color);

// Testo / singola lettera centrati attorno al punto (cx, cy).
void draw_text_centered(const char *text, float cx, float cy, int size, Color color);
void draw_char_centered(char ch, float cx, float cy, int size, Color color);

/*
 * Punto su una circonferenza divisa in 26 "posti" (uno per lettera).
 * Il posto 0 e' in alto, poi si va in senso orario.
 * slot puo' avere la virgola: serve per far ruotare l'anello interno in modo fluido.
*/
Vector2 ring_pos(Vector2 center, float radius, float slot);

// Riquadro con il tempo medio di cifratura (microsecondi) e il tempo per lettera.
void draw_time_box(int x, int y, double time_us, int letters);

// Riga verde/rossa che dice se decifrando si riottiene il testo in chiaro.
void draw_decrypt_check(int x, int y, int ok);

#endif
