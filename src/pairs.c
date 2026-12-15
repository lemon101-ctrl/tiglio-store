/* Coppie: scopri le carte a due a due con il mouse (o frecce e spazio).
   SPDX-License-Identifier: MIT */
#include "tiglio.h"

static const unsigned colors[8] = {0xef4444, 0xf59e0b, 0x22c55e, 0x3b82f6, 0x8b5cf6, 0xec4899, 0x14b8a6, 0x64748b};
static int card[16], state[16];       /* 0 coperta, 1 scoperta, 2 trovata */
static int first = -1, second = -1, moves, found, pointer;
static long long hide_at;

static void start(void)
{
    int i, j, t;
    for (i = 0; i < 16; i++) { card[i] = i / 2; state[i] = 0; }
    for (i = 15; i > 0; i--) { j = tg_random(i + 1); t = card[i]; card[i] = card[j]; card[j] = t; }
    first = second = -1;
    moves = found = 0;
}

static void shape(int kind, int x, int y)
{
    unsigned c = colors[kind];
    int i;
    if (kind % 4 == 0) tg_circle(x, y, 22, c);
    else if (kind % 4 == 1) tg_round(x - 20, y - 20, 41, 41, 8, c);
    else if (kind % 4 == 2)
        for (i = 0; i < 42; i++) tg_rect(x - i / 2, y - 21 + i, i + 1, 1, c);
    else {
        tg_line(x - 17, y - 17, x + 17, y + 17, 11, c);
        tg_line(x + 17, y - 17, x - 17, y + 17, 11, c);
    }
}

static void turn(int i)
{
    if (found == 8) { start(); return; }
    if (i < 0 || state[i] || second >= 0) return;
    state[i] = 1;
    if (first < 0) { first = i; return; }
    second = i;
    moves++;
    if (card[first] == card[second]) {
        state[first] = state[second] = 2;
        first = second = -1;
        found++;
    } else hide_at = tg_ticks() + 90;
}

static void draw(void)
{
    char text[24];
    int i;
    tg_clear(0x1e1b2e);
    for (i = 0; i < 16; i++) {
        int x = 100 + (i % 4) * 112, y = 12 + (i / 4) * 92;
        if (i == pointer) tg_round(x - 4, y - 4, 112, 92, 18, 0xffffff);
        tg_round(x, y, 104, 84, 14, state[i] ? 0xffffff : tg_accent());
        if (state[i]) shape(card[i], x + 52, y + 42);
        else tg_center(x, y + 24, 104, "?", 0xc4b5fd, TG_BIG);
    }
    tg_text(14, 14, tg_italian() ? "Mosse" : "Moves", 0x9a93b8, TG_SMALL);
    tg_format(moves, text);
    tg_text(14, 36, text, 0xffffff, TG_BIG);
    if (found == 8) {
        tg_round(170, 160, 300, 80, 20, tg_accent());
        tg_center(170, 180, 300, tg_italian() ? "Hai vinto!" : "You win!", 0xffffff, TG_BIG);
    }
}

int main(void)
{
    int was = 0;
    start();
    for (;;) {
        int k, x, y, buttons;
        tg_mouse(&x, &y, &buttons);
        if ((buttons & 1) && !was) {
            int i = -1;
            if (x >= 100 && x < 548 && y >= 12 && y < 380) i = (y - 12) / 92 * 4 + (x - 100) / 112;
            if (i >= 0) pointer = i;
            turn(i);
        }
        was = buttons & 1;
        while ((k = tg_key()) != 0) {
            if (k == TG_LEFT || k == 'a') pointer = (pointer + 15) % 16;
            else if (k == TG_RIGHT || k == 'd') pointer = (pointer + 1) % 16;
            else if (k == TG_UP || k == 'w') pointer = (pointer + 12) % 16;
            else if (k == TG_DOWN || k == 's') pointer = (pointer + 4) % 16;
            else if (k == ' ' || k == '\n') turn(pointer);
        }
        if (second >= 0 && tg_ticks() >= hide_at) {
            state[first] = state[second] = 0;
            first = second = -1;
        }
        draw();
        tg_present();
        tg_sleep(3);
    }
}
