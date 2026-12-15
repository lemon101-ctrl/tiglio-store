/* Tela: disegno con pennelli e colori; si salva e si ritrova alla riapertura.
   Mouse per disegnare; 1-8 colore, + e - pennello, c pulisce, s salva.
   SPDX-License-Identifier: MIT */
#include "tiglio.h"

#define CW 160          /* la tela salvata: 160x84 punti grandi 4x4 */
#define CH 84

static const unsigned colors[8] = {0xffffff, 0x111318, 0xef4444, 0xf59e0b, 0x22c55e, 0x3b82f6, 0x8b5cf6, 0xec4899};
static unsigned char cells[CW * CH];
static unsigned char packed[2047];
static int color = 1, size = 2, message;

static void paint(int cx, int cy)
{
    int x, y;
    for (y = -size; y <= size; y++)
        for (x = -size; x <= size; x++)
            if (x * x + y * y <= size * size && cx + x >= 0 && cy + y >= 0 && cx + x < CW && cy + y < CH)
                cells[(cy + y) * CW + cx + x] = (unsigned char)color;
}

/* Compressione a sequenze: (quanti, colore). */
static void save(void)
{
    int i = 0, n = 0;
    while (i < CW * CH && n < 2044) {
        int run = 1;
        while (run < 255 && i + run < CW * CH && cells[i + run] == cells[i]) run++;
        packed[n++] = (unsigned char)run;
        packed[n++] = cells[i];
        i += run;
    }
    tg_save(packed, n);
    message = i < CW * CH ? 2 : 1;
}

static void restore(void)
{
    int n = tg_load(packed, 2046), i = 0, k, p;
    for (p = 0; p + 1 < n; p += 2)
        for (k = 0; k < packed[p] && i < CW * CH; k++) cells[i++] = packed[p + 1] & 7;
}

static void draw(void)
{
    int i, x, y;
    tg_clear(0xf1f3f5);
    for (y = 0; y < CH; y++)
        for (x = 0; x < CW; x++) tg_rect(x * 4, y * 4, 4, 4, colors[cells[y * CW + x]]);
    for (i = 0; i < 8; i++) {
        if (i == color) tg_circle(30 + i * 40, 368, 18, 0x111318);
        tg_circle(30 + i * 40, 368, 15, 0xc9ced6);
        tg_circle(30 + i * 40, 368, 14, colors[i]);
    }
    tg_circle(372, 368, size * 4 + 2, colors[color] == 0xffffff ? 0xc9ced6 : colors[color]);
    tg_round(420, 350, 96, 36, 18, tg_accent());
    tg_center(420, 358, 96, tg_italian() ? "Salva" : "Save", 0xffffff, TG_SMALL);
    tg_round(524, 350, 96, 36, 18, 0xe4e7eb);
    tg_center(524, 358, 96, tg_italian() ? "Pulisci" : "Clear", 0x111318, TG_SMALL);
    if (message)
        tg_text(424, 326, message == 2 ? (tg_italian() ? "Salvata in parte" : "Partly saved")
                                       : (tg_italian() ? "Salvata" : "Saved"), 0x178a5e, TG_SMALL);
}

static void clear(void)
{
    int i;
    for (i = 0; i < CW * CH; i++) cells[i] = 0;
    message = 0;
}

int main(void)
{
    int was = 0, lx = 0, ly = 0;
    restore();
    for (;;) {
        int k, x, y, buttons;
        tg_mouse(&x, &y, &buttons);
        if (buttons & 1) {
            if (y >= 0 && y < CH * 4) {
                int cx = x / 4, cy = y / 4, i;
                if (was)
                    for (i = 0; i <= 12; i++) paint(lx + (cx - lx) * i / 12, ly + (cy - ly) * i / 12);
                else paint(cx, cy);
                lx = cx; ly = cy;
                was = 1;
                message = 0;
            } else if (!was && y >= 350) {
                if (x >= 10 && x < 330) color = (x - 10) / 40;
                else if (x >= 420 && x < 516) save();
                else if (x >= 524 && x < 620) clear();
            }
        } else was = 0;
        while ((k = tg_key()) != 0) {
            if (k >= '1' && k <= '8') color = k - '1';
            else if (k == '+' && size < 6) size++;
            else if (k == '-' && size > 0) size--;
            else if (k == 'c') clear();
            else if (k == 's') save();
        }
        draw();
        tg_present();
        tg_sleep(2);
    }
}
