/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Statistiche su un testo: frequenza delle lettere,
 *              indice di coincidenza e chi-quadro rispetto all'italiano.
 *              Servono a capire quanto un cifrato "assomiglia" ancora
 *              al testo originale, cioe' quanto e' facile da attaccare.
*/

#ifndef STATS_H
#define STATS_H

typedef struct {
    long   count[26];  // quante volte compare ogni lettera
    double freq[26];   // percentuale di ogni lettera
    int    total;      // lettere analizzate
    double ic;         // indice di coincidenza
    double chi2;       // chi-quadro rispetto alle frequenze dell'italiano
} Stats;

// Frequenze attese (%) delle lettere A..Z nella lingua italiana
extern const double ITALIAN_FREQ[26];

// ---------- Calcolo ----------

// s deve contenere solo lettere 'A'..'Z'; servono almeno 2 lettere.
void stats_compute(const char *s, int n, Stats *st);

// ---------- Interfaccia (usa la variabile globale `app`, vedi app.h) ----------

void stats_draw_tab(void);   // scheda: istogrammi, IC, chi-quadro, tempi

#endif
