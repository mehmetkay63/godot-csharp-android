#include "Engine.h"
#include "Renderer.h"

#include <iostream>

bool Engine::Initialize()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cout << "SDL initialization failed\n";
        return false;
    }

    window = SDL_CreateWindow(
        "Nova2D Engine",
        800,
        600,
        SDL_WINDOW_RESIZABLE
    );

    if (!window)
    {
        std::cout << "Window creation failed\n";
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer)
    {
        std::cout << "Renderer creation failed\n";
        return false;
    }

    running = true;

    std::cout << "Nova2D Engine Started!\n";

    return true;
}

void Engine::Run()
{
    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }

        Renderer::Clear(renderer);

        Renderer::Present(renderer);
    }
}

void Engine::Shutdown()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}
