#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <vector>

#include <Mine/Funcs.hpp>
#include <Mine/Structs.hpp>

int main()
{
    // SDL setup
    SDL_Init(SDL_INIT_EVERYTHING);
    SDL_Window *window = SDL_CreateWindow("BitBlaze", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 800, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, 0, 0);
    SDL_Event event;
    
    // Stuff
    Player player(new Object(0, Vector2(0, 0), Vector2(10, 10), SDL_Color{90, 170, 50, 255}, renderer));

    int map_number = 1;
    std::vector<Object> Map = GetMap(map_number, renderer, &player.Position);

    Uint64 NOW = SDL_GetPerformanceCounter();
    Uint64 LAST = 0;
    float deltaTime = 0;
    while(true)
    {
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();
        deltaTime = (float)((NOW-LAST)*100 / (double)(SDL_GetPerformanceFrequency()));

        // Render
        SDL_SetRenderDrawColor(renderer, 130, 50, 130, 255);
        SDL_RenderClear(renderer);

        for(Object o : Map)
        {
            o.Update(&player);
        }
        player.Update();

        SDL_RenderPresent(renderer);

        // Events
        if(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
                goto BREAKDOWN;
        }
    }
    BREAKDOWN:
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}