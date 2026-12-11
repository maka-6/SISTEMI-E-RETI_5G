/*
 * Autore: Makaoui Youness
 * Classe: 5G
 * Data: 8/12/2026
 * Descrizione: Piccoli elementi grafici riusati da tutte le schede.
*/

#include <math.h>
#include <stdio.h>

#include "widgets.h"

int button(float x, float y, float w, float h, const char *label, Color color){

    Rectangle area = { x, y, w, h };
    int mouse_over = CheckCollisionPointRec(GetMousePosition(), area);

    // il pulsante diventa piu' chiaro quando il mouse ci passa sopra
    Color background = color;
    if (mouse_over) {
        background = ColorBrightness(color, 0.2f);
    }

    DrawRectangleRec(area, background);
    DrawRectangleLinesEx(area, 2, DARKGRAY);

    // scritta centrata nel pulsante
    int text_w = MeasureText(label, 18);
    DrawText(label, (int)(x + (w - text_w) / 2), (int)(y + (h - 18) / 2), 18, WHITE);

    return mouse_over && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void draw_text_centered(const char *text, float cx, float cy, int size, Color color){

    int w = MeasureText(text, size);
    DrawText(text, (int)(cx - w / 2.0f), (int)(cy - size / 2.0f), size, color);
}

void draw_char_centered(char ch, float cx, float cy, int size, Color color){

    char text[2] = { ch, '\0' };   // una lettera trasformata in stringa
    draw_text_centered(text, cx, cy, size, color);
}

Vector2 ring_pos(Vector2 center, float radius, float slot){

    float slot_angle = 2.0f * PI / 26.0f;           // angolo occupato da una lettera
    float angle = -PI / 2.0f + slot * slot_angle;   // si parte da -90 gradi = in alto

    // coordinate polari -> cartesiane
    Vector2 p;
    p.x = center.x + cosf(angle) * radius;
    p.y = center.y + sinf(angle) * radius;
    return p;
}

void draw_time_box(int x, int y, double time_us, int letters){

    char text[64];

    DrawRectangle(x, y, 520, 110, COL_PANEL_BG);
    DrawRectangleLines(x, y, 520, 110, GRAY);

    DrawText("Tempo medio di cifratura", x + 14, y + 10, 20, DARKGRAY);

    snprintf(text, sizeof(text), "%.2f us", time_us);
    DrawText(text, x + 14, y + 38, 36, DARKGREEN);

    // tempo per singola lettera, in nanosecondi (1 us = 1000 ns)
    double ns_per_letter = 0.0;
    if (letters > 0) {
        ns_per_letter = time_us * 1000.0 / letters;
    }
    snprintf(text, sizeof(text), "%d lettere  -  %.2f ns per lettera", letters, ns_per_letter);
    DrawText(text, x + 14, y + 82, 18, GRAY);
}

void draw_decrypt_check(int x, int y, int ok){

    if (ok) {
        DrawText("Verifica: decifrando si riottiene il testo in chiaro", x, y, 18, DARKGREEN);
    } else {
        DrawText("Verifica: ERRORE, la decifratura non torna", x, y, 18, RED);
    }
}
