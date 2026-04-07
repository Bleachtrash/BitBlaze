#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_image.h>
#include <vector>
#include <iostream>
#include <string>
#include "Structs.h"
#include "Funcs.h"
#include "PlayerController.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

#pragma once
SDL_Window *window;
SDL_Renderer *renderer;
SDL_Event event;
int MapNum = 1;
std::vector<Object> Map = GetMap(MapNum);
PlayerController Player;
Vector2 CameraPos;
Box CameraBox;
Uint64 NOW;
Uint64 LAST;
float deltaTime;
bool quit;
bool UpdatePlayer = true;

void mainloop(void)
{
    if (quit)
    {
        SDL_Quit();
        SDL_DestroyWindow(window);
        SDL_DestroyRenderer(renderer);
        #ifdef __EMSCRIPTEN__
        emscripten_cancel_main_loop();  /* this should "kill" the app. */
        #else
        exit(0);
        #endif
    }
    LAST = NOW;
    NOW = SDL_GetPerformanceCounter();
    deltaTime = (float)((NOW - LAST)*100 / (double)SDL_GetPerformanceFrequency());

    SDL_SetRenderDrawColor(renderer, 130, 50, 130, 255);
    SDL_RenderClear(renderer);

    for(int i = 0; i < Map.size(); i++)
    {
        RenderObject(renderer, Map[i], CameraPos);
    }
    RenderObject(renderer, Player.object, CameraPos);

    SDL_RenderPresent(renderer);

    // if(Player.object.Position.y < 0)
    // {
    //     MapNum ++;
    //     Player.object.Position.y = WINDOW_HEIGHT - Player.object.Scale.y;
    //     Player.RespawnPoint = {Player.object.Position.x, Player.object.Position.y - 10};
    //     Map = GetMap(MapNum);
    // }
    // if(Player.object.Position.y > WINDOW_HEIGHT)
    // {
    //     MapNum --;
    //     Player.object.Position.y = 0;
    //     Map = GetMap(MapNum);
    // }

    if(UpdatePlayer)
        Player.Update(deltaTime, Map);

    if(Player.object.Position.y < 0)
        {
            MapNum ++;
            Player.object.Position.y = WINDOW_HEIGHT - Player.object.Scale.y;
            Player.RespawnPoint = Player.object.Position;
            Player.Last_Respawn.Start();
            Map = GetMap(MapNum);
        }
        if(Player.object.Position.y > WINDOW_HEIGHT+1)
        {
            MapNum --;
            Player.object.Position.y = 0;
            Player.RespawnPoint = Player.object.Position;
            Player.Last_Respawn.Start();
            Map = GetMap(MapNum, nullptr);
        }


    if(SDL_PollEvent(&event))
    {
        quit = (event.type == SDL_QUIT);
        UpdatePlayer = !(event.type == SDL_WINDOWEVENT);
    }
}

int main()
{
    SDL_Init(SDL_INIT_EVERYTHING);
    window = SDL_CreateWindow("Platformer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE);
    renderer = SDL_CreateRenderer(window, 0, 0);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_RenderSetLogicalSize(renderer, 1280, 720);

    // string MapFile = "./Media/Maps/Map" + (char)(MapNum-49);

    Player.object = {1, {200, 515}, {10, 10}, {90, 170, 50, 255}};
    Player.RespawnPoint = Player.object.Position;
    Player.Last_Respawn.Start();

    CameraPos = {0, 0};
    CameraBox = {{WINDOW_WIDTH/8, WINDOW_HEIGHT/6}, {WINDOW_WIDTH*3/5, WINDOW_HEIGHT*2/3}};

    bool UpdateCamera = false;

    NOW = SDL_GetPerformanceCounter();
    LAST = 0;
    deltaTime = 0;
    quit = false;

    #ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(mainloop, 0, 1);
    #else
    while (true) { mainloop(); }
    #endif

    return 0;
}