#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <vector>

#include <Mine/Funcs.hpp>
#include <Mine/Structs.hpp>

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

int main()
{
    // SDL setup
    SDL_Init(SDL_INIT_EVERYTHING);
    SDL_Window *window = SDL_CreateWindow("BitBlaze", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, 0, 0);
    SDL_Event event;
    
    // Stuff
    Player player(new Object(0, Vector2(0, 0), Vector2(10, 10), SDL_Color{90, 170, 50, 255}, renderer));

    int map_number = 1;
    std::vector<Object> Map = GetMap(map_number, renderer, &player.Position);
    player.respawn_point = player.Position;

    while(true)
    {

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
        if(player.Position.y < 0)
        {
            map_number++;
            player.Position.y = WINDOW_HEIGHT - player.Scale.y;
            Map = GetMap(map_number, renderer, &player.respawn_point);
        }
        else if(player.Position.y > WINDOW_HEIGHT+1)
        {
            map_number--;
            player.Position.y = 0;
            Map = GetMap(map_number, renderer, &player.respawn_point);
        }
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