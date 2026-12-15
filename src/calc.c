/* Calcolatrice con due decimali. Mouse o tastiera (numeri, + - * /, Invio, c).
   SPDX-License-Identifier: MIT */
#include "tiglio.h"

#define UNIT 100            /* numeri in centesimi: niente virgola mobile */
#define MAXV 999999999999LL

static const char *const keys[20] = {
    "C", "+/-", "%", "/", "7", "8", "9", "*", "4", "5", "6", "-", "1", "2", "3", "+", "0", ".", "<", "="};

static long long shown, stored;
static int decimals = -1, operation, fresh = 1, error;

static void apply(void)
{
    if (operation == '+') stored += shown;
    else if (operation == '-') stored -= shown;
    else if (operation == '*') stored = stored * shown / UNIT;
    else if (operation == '/') {
        if (!shown) error = 1;
        else stored = stored * UNIT / shown;
    } else stored = shown;
    if (stored > MAXV || stored < -MAXV) error = 1;
    shown = stored;
}

static void press(char k)
{
    if (error && k != 'c') return;
    if (k >= '0' && k <= '9') {
        int d = k - '0';
        if (fresh) { shown = 0; fresh = 0; decimals = -1; }
        if (decimals < 0) { if (shown < MAXV / 1000) shown = shown * 10 + d * UNIT; }
        else if (decimals == 0) { shown += d * 10; decimals = 1; }
        else if (decimals == 1) { shown += d; decimals = 2; }
    } else if (k == '.') {
        if (fresh) { shown = 0; fresh = 0; decimals = -1; }
        if (decimals < 0) decimals = 0;
    } else if (k == 'c') {
        shown = stored = 0;
        operation = error = 0;
        decimals = -1;
        fresh = 1;
    } else if (k == 'n') shown = -shown;
    else if (k == '%') { shown /= 100; fresh = 1; }
    else if (k == '<') {
        if (decimals == 2) { shown -= shown % 10; decimals = 1; }
        else if (decimals == 1) { shown -= shown % UNIT; decimals = 0; }
        else if (decimals == 0) decimals = -1;
        else shown = shown / UNIT / 10 * UNIT;
    } else if (k == '=') {
        if (operation) apply();
        operation = 0;
        fresh = 1;
    } else {
        if (!fresh || !operation) apply();
        operation = k;
        fresh = 1;
    }
}

static void draw(int mx, int my)
{
    char text[32], part[8];
    long long v = shown < 0 ? -shown : shown;
    int i, n = 0;

    tg_clear(0x111318);
    if (shown < 0) text[n++] = '-';
    tg_format(v / UNIT, text + n);
    n = tg_text_length(text);
    if (v % UNIT || decimals >= 0) {
        text[n++] = '.';
        text[n++] = (char)('0' + v / 10 % 10);
        text[n++] = (char)('0' + v % 10);
        text[n] = 0;
    }
    if (operation) {
        part[0] = (char)operation;
        part[1] = 0;
        tg_text(180, 22, part, 0x8b95a7, TG_BIG);
    }
    tg_text(460 - tg_width(error ? "Error" : text, TG_BIG), 22, error ? "Error" : text, 0xffffff, TG_BIG);
    for (i = 0; i < 20; i++) {
        int x = 170 + (i % 4) * 76, y = 76 + (i / 4) * 63;
        int hover = mx >= x && mx < x + 70 && my >= y && my < y + 57;
        unsigned color = i % 4 == 3 ? tg_accent() : i < 3 ? 0x4b5563 : 0x2a2f3a;
        tg_round(x, y, 70, 57, 16, hover ? color + 0x161616 : color);
        tg_center(x, y + 9, 70, keys[i], 0xffffff, TG_BIG);
    }
}

int main(void)
{
    int was = 0;
    for (;;) {
        int k, x, y, buttons;
        tg_mouse(&x, &y, &buttons);
        if ((buttons & 1) && !was && x >= 170 && x < 474 && y >= 76 && y < 391) {
            int i = (y - 76) / 63 * 4 + (x - 170) / 76;
            press(i == 0 ? 'c' : i == 1 ? 'n' : keys[i][0]);
        }
        was = buttons & 1;
        while ((k = tg_key()) != 0) press(k == '\n' ? '=' : k == '\b' ? '<' : (char)k);
        draw(x, y);
        tg_present();
        tg_sleep(3);
    }
}
