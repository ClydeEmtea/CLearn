#ifndef RENDERER_H
#define RENDERER_H

#include <SDL.h>

void renderer_init(SDL_Renderer* renderer);
void renderer_render(SDL_Renderer* renderer);
void renderer_destroy(void);

#endif
