/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Cifrario di Vigenere. E' un Cesare con una chiave diversa per
 *              ogni lettera: la parola chiave si ripete lungo il testo e la
 *              lettera i-esima viene cifrata con  C = (P + K[i mod lunghezza]) mod 26.
*/

#ifndef VIGENERE_H
#define VIGENERE_H

// ---------- Algoritmo ----------
// Tutte le funzioni lavorano su testo e chiave gia' puliti (solo lettere 'A'..'Z').

// Cella della tabula recta: riga = lettera della chiave, colonna = lettera in chiaro.
char vigenere_tabula(int row, int col);

// Tutti i dati di un singolo passo di cifratura (servono per l'animazione).
typedef struct {
    int  pos;      // posizione della lettera nel testo
    char plain;    // lettera in chiaro
    char key;      // lettera della chiave usata
    char cipher;   // lettera cifrata
    int  row;      // riga nella tabula recta    (0..25) = lettera della chiave
    int  col;      // colonna nella tabula recta (0..25) = lettera in chiaro
} VigStep;

VigStep vigenere_step(const char *in, int i, const char *key, int key_len);

void vigenere_encrypt(const char *in, char *out, int n, const char *key, int key_len);
void vigenere_decrypt(const char *in, char *out, int n, const char *key, int key_len);

// ---------- Stato e interfaccia (usano la variabile globale `app`, vedi app.h) ----------

void vigenere_init(void);                  // chiave e velocita' iniziali
void vigenere_recalculate(int reps);       // cifra, verifica, statistiche e tempo medio
void vigenere_update_animation(float dt);  // avanza l'animazione, a ogni frame
void vigenere_draw_key_box(void);          // barra in alto: casella della chiave
void vigenere_draw_tab(void);              // scheda: tabula recta + passo passo

#endif
