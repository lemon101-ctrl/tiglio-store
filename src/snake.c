/* Serpente: frecce o w a s d, spazio per ricominciare. Il record resta salvato.
   SPDX-License-Identifier: MIT */
#include "tiglio.h"

#define GW 32
#define GH 18
#define CELL 20

static int sx[GW * GH], sy[GW * GH], length, dx, dy, ndx, ndy, fx, fy, over, best;

static int on_snake(int x, int y)
{
    int i;
    for (i = 0; i < length; i++)
        if (sx[i] == x && sy[i] == y) return 1;
    return 0;
}

static void food(void)
{
    do { fx = tg_random(GW); fy = tg_random(GH); } while (on_snake(fx, fy));
}

static void start(void)
{
    int i;
    length = 4;
    for (i = 0; i < length; i++) { sx[i] = 10 - i; sy[i] = 9; }
    dx = ndx = 1;
    dy = ndy = 0;
    over = 0;
    food();
}

static void step(void)
{
    int i, x, y;
    dx = ndx; dy = ndy;
    x = sx[0] + dx; y = sy[0] + dy;
    if (x < 0 || y < 0 || x >= GW || y >= GH || (on_snake(x, y) && !(x == sx[length - 1] && y == sy[length - 1]))) {
        over = 1;
        if (length - 4 > best) { best = length - 4; tg_save(&best, sizeof(best)); }
        return;
    }
    if (x == fx && y == fy && length < GW * GH - 1) length++;
    for (i = length - 1; i > 0; i--) { sx[i] = sx[i - 1]; sy[i] = sy[i - 1]; }
    sx[0] = x; sy[0] = y;
    if (x == fx && y == fy) food();
}

static void draw(void)
{
    char score[24];
    int i;
    tg_clear(0x0f1a14);
    for (i = 0; i < GW * GH; i++)
        if ((i / GW + i % GW) & 1) tg_rect((i % GW) * CELL, 40 + (i / GW) * CELL, CELL, CELL, 0x122019);
    tg_circle(fx * CELL + 10, 40 + fy * CELL + 10, 8, 0xf43f5e);
    for (i = length - 1; i >= 0; i--)
        tg_round(sx[i] * CELL + 1, 40 + sy[i] * CELL + 1, CELL - 2, CELL - 2, 7, i ? tg_accent() + 0x203020 : 0xffffff);
    tg_text(16, 10, tg_italian() ? "Punti" : "Score", 0x86a596, TG_SMALL);
    tg_format(length - 4, score);
    tg_text(70, 4, score, 0xffffff, TG_BIG);
    tg_text(520, 10, tg_italian() ? "Record" : "Best", 0x86a596, TG_SMALL);
    tg_format(best, score);
    tg_text(590, 4, score, 0xfbbf24, TG_BIG);
    if (over) {
        tg_round(170, 140, 300, 120, 20, 0xffffff);
        tg_center(170, 160, 300, tg_italian() ? "Partita finita" : "Game over", 0x111318, TG_BIG);
        tg_center(170, 214, 300, tg_italian() ? "Spazio per ricominciare" : "Space to play again", 0x6b7280, TG_SMALL);
    }
}

int main(void)
{
    long long next = 0;
    tg_load(&best, sizeof(best));
    start();
    for (;;) {
        int k;
        while ((k = tg_key()) != 0) {
            if ((k == TG_UP || k == 'w') && !dy) { ndx = 0; ndy = -1; }
            else if ((k == TG_DOWN || k == 's') && !dy) { ndx = 0; ndy = 1; }
            else if ((k == TG_LEFT || k == 'a') && !dx) { ndx = -1; ndy = 0; }
            else if ((k == TG_RIGHT || k == 'd') && !dx) { ndx = 1; ndy = 0; }
            else if (k == ' ' && over) start();
        }
        if (!over && tg_ticks() >= next) {
            next = tg_ticks() + (length < 30 ? 13 - length / 5 : 7);
            step();
        }
        draw();
        tg_present();
        tg_sleep(2);
    }
}
