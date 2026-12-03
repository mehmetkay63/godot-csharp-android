#include "Renderer.h"

void Renderer::Clear(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(
        renderer,
        30, 30, 40, 255
    );

    SDL_RenderClear(renderer);
}

void Renderer::Present(SDL_Renderer* renderer)
{
    SDL_RenderPresent(renderer);
}
