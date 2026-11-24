#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Force KMSDRM backend
    SDL_SetHint(SDL_HINT_VIDEODRIVER, "kmsdrm");
    
    // Try different device indices (0, 1, 2...)
    int device_index = 0;
    if (argc > 1) {
        device_index = atoi(argv[1]);
    }
    SDL_SetHint(SDL_HINT_KMSDRM_DEVICE_INDEX, device_index);

    printf("Using KMSDRM device index: %d\n", device_index);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    // Try desktop mode (uses current resolution) instead of forced 640x480
    SDL_Window *win = SDL_CreateWindow("bas2c test",
                                       SDL_WINDOWPOS_UNDEFINED,
                                       SDL_WINDOWPOS_UNDEFINED,
                                       0, 0,
                                       SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (!win) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    int w, h;
    SDL_GetWindowSize(win, &w, &h);
    printf("Window size: %dx%d\n", w, h);

    SDL_Renderer *rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!rend) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    // Clear screen first (black)
    SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
    SDL_RenderClear(rend);
    SDL_RenderPresent(rend);
    usleep(100000);  // 100ms delay

    // Draw test pattern: 4 colored quadrants at actual window size
    int qw = w / 2;
    int qh = h / 2;

    SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);  // Red
    SDL_Rect r1 = {0, 0, qw, qh};
    SDL_RenderFillRect(rend, &r1);

    SDL_SetRenderDrawColor(rend, 0, 255, 0, 255);  // Green
    SDL_Rect r2 = {qw, 0, qw, qh};
    SDL_RenderFillRect(rend, &r2);

    SDL_SetRenderDrawColor(rend, 0, 0, 255, 255);  // Blue
    SDL_Rect r3 = {0, qh, qw, qh};
    SDL_RenderFillRect(rend, &r3);

    SDL_SetRenderDrawColor(rend, 255, 255, 255, 255);  // White
    SDL_Rect r4 = {qw, qh, qw, qh};
    SDL_RenderFillRect(rend, &r4);

    SDL_RenderPresent(rend);

    printf("Test pattern displayed. Window: %dx%d\n", w, h);
    printf("Press ENTER to exit...\n");
    getchar();

    SDL_DestroyRenderer(rend);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
