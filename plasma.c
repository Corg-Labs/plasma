/*
 * plasma.c - Classic demoscene plasma effect (SDL2)
 *
 * Four sine waves summed per pixel produce a never-repeating
 * organic colour field.  Rendered at true colour per pixel
 * via SDL2 with a cosine RGB palette.
 *
 * Build:
 *   gcc plasma.c -o plasma -lm $(sdl2-config --cflags --libs)
 * Run:
 *   ./plasma
 *
 * Controls:
 *   ESC or Q  - quit
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <signal.h>
#include <SDL.h>

#define WIN_W  960
#define WIN_H  640

static volatile int running = 1;
static void handle_sigint(int s) { (void)s; running = 0; }

static void cosine_palette(float t, float *r, float *g, float *b)
{
    *r = 0.5f + 0.5f * cosf(6.28318f * (t + 0.00f));
    *g = 0.5f + 0.5f * cosf(6.28318f * (t + 0.33f));
    *b = 0.5f + 0.5f * cosf(6.28318f * (t + 0.66f));
}

int main(void)
{
    signal(SIGINT, handle_sigint);

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *win = SDL_CreateWindow(
        "Plasma Effect",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIN_W, WIN_H, SDL_WINDOW_SHOWN);
    if (!win) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Surface *surf = SDL_GetWindowSurface(win);
    SDL_PixelFormat *fmt = surf->format;
    int pitch = surf->pitch / 4;

    double t = 0;

    while (running) {
        Uint32 frame_start = SDL_GetTicks();

        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = 0;
            if (ev.type == SDL_KEYDOWN &&
                (ev.key.keysym.sym == SDLK_ESCAPE ||
                 ev.key.keysym.sym == SDLK_q))
                running = 0;
        }

        if (SDL_MUSTLOCK(surf))
            SDL_LockSurface(surf);

        Uint32 *pixels = (Uint32 *)surf->pixels;

        for (int y = 0; y < WIN_H; y++) {
            double yy = y;
            Uint32 *row = &pixels[y * pitch];
            for (int x = 0; x < WIN_W; x++) {
                double xx = x;
                double v = sin(xx * 0.02 + t)
                         + sin(yy * 0.03 + t * 1.3)
                         + sin((xx + yy) * 0.015 + t * 0.7)
                         + sin(sqrt((xx - WIN_W/2.0)*(xx - WIN_W/2.0)
                                  + (yy - WIN_H/2.0)*(yy - WIN_H/2.0)) * 0.03 - t);
                float p = (float)((v + 4.0) / 8.0);
                float r, g, b;
                cosine_palette(p, &r, &g, &b);
                row[x] = SDL_MapRGB(fmt,
                    (Uint8)(r * 255),
                    (Uint8)(g * 255),
                    (Uint8)(b * 255));
            }
        }

        if (SDL_MUSTLOCK(surf))
            SDL_UnlockSurface(surf);

        SDL_UpdateWindowSurface(win);

        t += 0.15;

        Uint32 elapsed = SDL_GetTicks() - frame_start;
        if (elapsed < 33)
            SDL_Delay(33 - elapsed);
    }

    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
