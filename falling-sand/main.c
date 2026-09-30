#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "simulation.h"
#include "renderer.h"

int main(void) {
    if ((SDL_Init(SDL_INIT_VIDEO) == -1)) {
        printf("Could not initialize SDL: %s\n", SDL_GetError());
        exit(-1);
    }

    SDL_Window* window = SDL_CreateWindow("Falling sand", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_RenderSetVSync(renderer, 0);

    bool running = true;
    SDL_Event event;

    int radius = 50;
    Cell selected_material = SAND;

    simulation_init();
    renderer_init(renderer);

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;

        
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_s) {
                    selected_material = SAND;
                }
                else if (event.key.keysym.sym == SDLK_w) {
                    selected_material = WATER;
                } else if (event.key.keysym.sym == SDLK_e) {
                    selected_material = STONE;
                } else if (event.key.keysym.sym == SDLK_q) {
                    selected_material = STEAM;
                } else if (event.key.keysym.sym == SDLK_r) {
                    simulation_reset();
                }


            }
        }

        int mouse_x;
        int mouse_y;

        Uint32 mouse_state = SDL_GetMouseState(&mouse_x, &mouse_y);

        if (mouse_state & SDL_BUTTON(SDL_BUTTON_LEFT)) {
            for (int y = -radius; y <= radius; y++) {
                for (int x = -radius; x <= radius; x++) {

                    if ((x * x + y * y <= radius * radius) && (rand() % 10 == 0)) {
                        simulation_set_cell(
                            mouse_x + x,
                            mouse_y + y,
                            selected_material
                        );
                    }
                }
            }
        }

        simulation_update();

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

        renderer_render(renderer);

        SDL_Delay(1);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    renderer_destroy();
 
    SDL_Quit();
    return 0;
}
