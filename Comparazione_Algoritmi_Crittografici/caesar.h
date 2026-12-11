/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Cifrario di Cesare. Ogni lettera viene spostata in avanti
 *              di k posizioni nell'alfabeto:  C = (P + k) mod 26.
*/

#ifndef CAESAR_H
#define CAESAR_H

// ---------- Algoritmo ----------
// Tutte le funzioni lavorano su testo gia' pulito (solo lettere 'A'..'Z').
// shift puo' essere qualsiasi intero, anche negativo: viene ridotto modulo 26.

char caesar_shift_char(char c, int shift);   // cifra una sola lettera (usata anche dal disco)

void caesar_encrypt(const char *in, char *out, int n, int shift);
void caesar_decrypt(const char *in, char *out, int n, int shift);

// ---------- Stato e interfaccia (usano la variabile globale `app`, vedi app.h) ----------

void caesar_init(void);                  // valori iniziali della chiave
void caesar_recalculate(int reps);       // cifra, verifica, statistiche e tempo medio
void caesar_update_animation(float dt);  // fa ruotare il disco, a ogni frame
void caesar_draw_key_box(void);          // barra in alto: chiave k con pulsanti - e +
void caesar_draw_tab(void);              // scheda: disco cifrante + pannello

#endif
