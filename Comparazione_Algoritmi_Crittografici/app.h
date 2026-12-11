/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Stato condiviso del programma (struct App) e funzioni di app.c.
 *              Tutti i moduli leggono e scrivono i dati attraverso la variabile
 *              globale `app`, cosi' nessuna funzione deve passarsi decine di parametri.
*/

#ifndef APP_H
#define APP_H

#include "stats.h"

#define MAX_TEXT 65536   // lettere massime del testo (+1 per il '\0')
#define MAX_KEY  16      // lettere massime della chiave di Vigenere

// Dimensioni della finestra in pixel
#define WINDOW_W 1280
#define WINDOW_H 800

// Le tre schede (tab) dell'interfaccia
typedef enum { TAB_CAESAR, TAB_VIGENERE, TAB_STATS } Tab;

// Tutto lo stato del programma in un unico posto.
typedef struct {

    // ---------- testi: contengono SOLO lettere maiuscole A-Z ----------
    char plain[MAX_TEXT];          // testo in chiaro
    char cipher_caesar[MAX_TEXT];  // testo cifrato con Cesare
    char cipher_vig[MAX_TEXT];     // testo cifrato con Vigenere
    int  text_len;                 // numero di lettere (uguale per tutti e tre)

    // ---------- Cesare ----------
    int   shift;                   // chiave k (da 1 a 25)
    float shift_anim;              // valore "in movimento" verso shift: fa ruotare il disco in modo fluido
    int   caesar_decrypt_ok;       // 1 se decifrando si riottiene il testo in chiaro

    // ---------- Vigenere ----------
    char  vig_key[MAX_KEY + 1];    // parola chiave (solo A-Z)
    int   vig_key_len;
    int   vig_has_key;             // 0 se la chiave e' vuota: in quel caso non si cifra
    int   vig_decrypt_ok;          // 1 se decifrando si riottiene il testo in chiaro
    int   key_box_active;          // 1 mentre l'utente sta scrivendo nella casella della chiave
    int   vig_step;                // lettera mostrata nell'animazione passo passo
    int   vig_playing;             // 1 = animazione in corso
    float vig_timer;               // secondi passati dall'ultimo passo
    int   vig_speed_index;         // posizione nella tabella delle velocita' (vedi vigenere.c)

    // ---------- risultati ----------
    Stats  stats_plain;            // statistiche del testo in chiaro
    Stats  stats_caesar;           // statistiche del cifrato di Cesare
    Stats  stats_vig;              // statistiche del cifrato di Vigenere
    double time_caesar_us;         // tempo medio di UNA cifratura, in microsecondi
    double time_vig_us;

    // ---------- interfaccia ----------
    Tab tab;                       // scheda visibile
} App;

extern App app;                    // l'unica istanza, definita in main.c


// ---------- Funzioni (app.c) ----------

void app_init(const char *raw_text);  // pulisce il testo grezzo e prepara tutto
void app_recalculate(void);           // rifa' cifrature, statistiche e tempi (dopo un cambio di chiave)
void app_update(float dt);            // tasti e animazioni, da chiamare a ogni frame
void app_draw(void);                  // barra in alto + scheda aperta

#endif
