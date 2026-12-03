#pragma once

#include <SDL3/SDL.h>

class Engine
{
public:

    bool Initialize();

    void Run();

    void Shutdown();

private:

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    bool running = false;
};
