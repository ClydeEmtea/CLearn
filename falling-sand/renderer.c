#include "renderer.h"
#include "simulation.h"

static SDL_Texture* texture = NULL;
static Uint32* pixel_buffer = NULL;

static inline Uint32 cell_to_color(Cell cell) {
    switch (cell) {
        case SAND:  return 0xFF32C8FF; // ABGR: A=FF, B=32, G=C8, R=FF (viz pozn. níže)
        case WATER: return 0xFFFF6400;
        case STONE: return 0xFF808080;
        case STEAM: return 0xAAD3D3D3;
        default:    return 0xFF000000; // černá, plně neprůhledná
    }
}

void renderer_init(SDL_Renderer* renderer) {
    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ABGR8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH, HEIGHT
    );

    pixel_buffer = malloc(sizeof(Uint32) * WIDTH * HEIGHT);
}

void renderer_render(SDL_Renderer* renderer) {

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel_buffer[y * WIDTH + x] = cell_to_color(simulation_get_cell(x, y));
        }
    }

    SDL_UpdateTexture(texture, NULL, pixel_buffer, WIDTH * sizeof(Uint32));

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

void renderer_destroy(void) {
    if (texture) SDL_DestroyTexture(texture);
    if (pixel_buffer) free(pixel_buffer);
}
