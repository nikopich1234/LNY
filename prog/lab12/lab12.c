#define PNTR_PIXELFORMAT_RGBA
#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_IMPLEMENTATION
#include "pntr.h"
#include "extensions/pntr_cute_png.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE    800
#define SECTORS 8      
#define RINGS   6       
#define COLS    3       

static double frnd(void) { return rand() / (double)RAND_MAX; }

static pntr_color random_color(void) {
    static const unsigned char pal[][3] = {
        {230, 60, 50}, {240, 130, 40}, {245, 200, 40}, {150, 190, 50},
        {40, 160, 110}, {40, 170, 190}, {50, 120, 210}, {90, 70, 170},
        {200, 70, 140}, {110, 70, 45}, {70, 90, 60}, {235, 235, 225}
    };
    int n = sizeof(pal) / sizeof(pal[0]);
    int k = rand() % n;
    int d = (int)(frnd() * 40) - 20;                 
    int r = pal[k][0] + d, g = pal[k][1] + d, b = pal[k][2] + d;
    if (r < 0) r = 0; if (r > 255) r = 255;
    if (g < 0) g = 0; if (g > 255) g = 255;
    if (b < 0) b = 0; if (b > 255) b = 255;
    return pntr_new_color(r, g, b, 255);
}

static void fill_tri(pntr_image* img, double x1, double y1, double x2, double y2,
                     double x3, double y3, pntr_color c) {
    int ax = (int)lround(x1), ay = (int)lround(y1);
    int bx = (int)lround(x2), by = (int)lround(y2);
    int cx = (int)lround(x3), cy = (int)lround(y3);
    pntr_draw_triangle_fill(img, ax, ay, bx, by, cx, cy, c);
    pntr_draw_triangle(img, ax, ay, bx, by, cx, cy, c);   
}

int main() {
    srand(7);

    const double cx = SIZE / 2.0, cy = SIZE / 2.0;
    const double R = SIZE / 2.0 - 10;
    const double alpha = M_PI / SECTORS;
    const double Rmax = R * 1.15;                    
    const double dr = Rmax / RINGS;
    const double da = alpha / COLS;

    static double px[RINGS + 1][COLS + 3], py[RINGS + 1][COLS + 3];
    for (int i = 0; i <= RINGS; i++) {
        for (int j = 0; j < COLS + 3; j++) {
            double r = i * dr;
            double a = (j - 1) * da;
            if (i > 0) {
                r += (frnd() - 0.5) * dr * 0.7;
                a += (frnd() - 0.5) * da * 0.7;
            }
            px[i][j] = cx + r * cos(a);
            py[i][j] = cy + r * sin(a);
        }
    }

    pntr_image* src = pntr_gen_image_color(SIZE, SIZE, PNTR_WHITE);
    for (int i = 0; i < RINGS; i++) {
        for (int j = 0; j < COLS + 2; j++) {
            fill_tri(src, px[i][j], py[i][j], px[i+1][j], py[i+1][j],
                     px[i+1][j+1], py[i+1][j+1], random_color());
            fill_tri(src, px[i][j], py[i][j], px[i][j+1], py[i][j+1],
                     px[i+1][j+1], py[i+1][j+1], random_color());
        }
    }

    pntr_image* dst = pntr_gen_image_color(SIZE, SIZE, PNTR_WHITE);
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            double dx = x - cx, dy = y - cy;
            double r = sqrt(dx * dx + dy * dy);
            if (r > R) continue;

            double a = atan2(dy, dx);
            if (a < 0) a += 2 * M_PI;
            a = fmod(a, 2 * alpha);
            if (a > alpha) a = 2 * alpha - a;

            int sx = (int)lround(cx + r * cos(a));
            int sy = (int)lround(cy + r * sin(a));
            if (sx < 0 || sx >= SIZE || sy < 0 || sy >= SIZE) continue;

            pntr_draw_point(dst, x, y, pntr_image_get_color(src, sx, sy));
        }
    }

    pntr_font* font = pntr_load_font_default();
    pntr_draw_text(dst, font, "Kaleidoscope", 10, 10, PNTR_BLACK);

    pntr_save_image(dst, "kaleidoscope.png");

    pntr_unload_font(font);
    pntr_unload_image(src);
    pntr_unload_image(dst);
    return 0;
}