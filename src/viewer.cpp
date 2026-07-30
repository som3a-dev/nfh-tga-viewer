#include <SDL3/SDL.h>
#include <stdio.h>

static SDL_Window* window = nullptr;
static SDL_Renderer* renderer = nullptr;

static bool running = true;

static int window_width = 800;
static int window_height = 800;

int main(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) == false)
    {
        SDL_Log("SDL init error: %s\n", SDL_GetError());
        return -1;
    }

    window =
        SDL_CreateWindow("nfh-tga-viewer | by som3a-dev", window_width,
                         window_height, SDL_WINDOW_OPENGL);
    if (window == nullptr)
    {
        SDL_Log("Window creation error: %s\n", SDL_GetError());
        return -1;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr)
    {
        SDL_Log("Renderer creation error: %s\n", SDL_GetError());
        return -1;
    }

    SDL_Event e;
    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_EVENT_QUIT: {
                running = false;
            }
            break;

            case SDL_EVENT_KEY_DOWN: {
            }
            break;
            }
        }

        SDL_SetRenderDrawColor(renderer, 230, 230, 230, 255);
        SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
