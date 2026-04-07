#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <vector>
#include <iostream>
#include <string>
#include "Structs.h"
#include "Funcs.h"
#include "PlayerController.h"

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

int main()
{
    SDL_Init(SDL_INIT_EVERYTHING);
    TTF_Init();
    SDL_Window *window = SDL_CreateWindow("Bit Blaze", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, 0, 0);
    SDL_Surface *IconSurface = IMG_Load("./Media/Icon.png");
    SDL_SetWindowIcon(window, IconSurface);
    SDL_FreeSurface(IconSurface);
    SDL_Event event;

    SDL_RenderSetLogicalSize(renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_GameController *Contorller = SDL_GameControllerOpen(0);
    

    int MapNum = 1;

    PlayerController Player;
    Player.object = {1, {200, 530}, {10, 10}, {90, 170, 50, 255}};

    // Load_Save(&MapNum, &Player.RespawnPoint);
    // Player.Last_Respawn.Start();

    std::vector<Object> Map;

    // Player.object.Position = Player.RespawnPoint;
    // Player.RespawnPoint = Player.object.Position;
    if(Load_Save(&MapNum, &Player.RespawnPoint))
    {
        Map = GetMap(MapNum, nullptr);
    }
    else
    {
        Map = GetMap(MapNum, &Player.RespawnPoint);
    }
    Player.object.Position = Player.RespawnPoint;
    Player.Last_Respawn.Start();


    Vector2 CameraPos = {0, 0};
    Box CameraBox = {{WINDOW_WIDTH/8, WINDOW_HEIGHT/6}, {WINDOW_WIDTH*3/5, WINDOW_HEIGHT*2/3}};

    Object PauseBg = {0, {0, 0}, {WINDOW_WIDTH, WINDOW_HEIGHT}, {0, 0, 0, 200}};
    int pauseType = 0;
    Textbox Resume = Create_Textbox(Object{0, Vector2{WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 100}, Vector2{200, 50}, SDL_Color{100, 100, 100, 255}}, "./Media/Fonts/TypeWheel.ttf", {255, 255, 255, 255}, 25, "Resume");
    Textbox Options = Create_Textbox(Object{0, Vector2{WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 25}, Vector2{200, 50}, SDL_Color{100, 100, 100, 255}}, "./Media/Fonts/TypeWheel.ttf", {255, 255, 255, 255}, 25, "Options");
    Textbox Quit = Create_Textbox(Object{0, Vector2{WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 + 50}, Vector2{200, 50}, SDL_Color{100, 100, 100, 255}}, "./Media/Fonts/TypeWheel.ttf", {255, 255, 255, 255}, 25, "Quit");

    Textbox FullScreen = Create_Textbox(Object{0, Vector2{WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 100}, Vector2{200, 50}, SDL_Color{100, 100, 100, 255}}, "./Media/Fonts/TypeWheel.ttf", {255, 255, 255, 255}, 25, "FullScreen");
    Textbox Windowed = Create_Textbox(Object{0, Vector2{WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 25}, Vector2{200, 50}, SDL_Color{100, 100, 100, 255}}, "./Media/Fonts/TypeWheel.ttf", {255, 255, 255, 255}, 25, "Windowed");
    Textbox Back = Create_Textbox(Object{0, Vector2{WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 + 50}, Vector2{200, 50}, SDL_Color{100, 100, 100, 255}}, "./Media/Fonts/TypeWheel.ttf", {255, 255, 255, 255}, 25, "Back");


    std::vector<Textbox*> Buttons1 = {&Resume, &Options, &Quit};
    std::vector<Textbox*> Buttons2 = {&FullScreen, &Windowed, &Back};
    float SelectCoolDown = 200;
    Timer SinceLastSelect;
    SinceLastSelect.Start();

    bool UpdatePlayer = true;

    Vector2_int MousePos;

    Uint64 NOW = SDL_GetPerformanceCounter();
    Uint64 LAST = 0;
    float deltaTime = 0;
    bool quit = false;
    while(!quit)
    {
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();
        deltaTime = (float)((NOW - LAST)*100 / (double)SDL_GetPerformanceFrequency());
        SDL_GetMouseState(&MousePos.x, &MousePos.y);
        int Wind_w, Wind_h;
        SDL_GetWindowSize(window, &Wind_w, &Wind_h);
        MousePos.x *= (float)WINDOW_WIDTH/(float)Wind_w;
        MousePos.y *= (float)WINDOW_HEIGHT/(float)Wind_h;

        SDL_SetRenderDrawColor(renderer, 130, 50, 130, 255);
        SDL_RenderClear(renderer);

        for(int i = 0; i < Map.size(); i++)
        {
            RenderObject(renderer, Map[i], CameraPos);
        }
        RenderObject(renderer, Player.object, CameraPos);

        if(pauseType != 0)
        {
            RenderObject(renderer, PauseBg, CameraPos);
            if(pauseType == 1)
            {
                for(int i = 0; i < Buttons1.size(); i++)
                {
                    Render_Textbox(renderer, Buttons1[i]);
                }
            }
            else if(pauseType == 2)
            {
                for(int i = 0; i < Buttons2.size(); i++)
                {
                    Render_Textbox(renderer, Buttons2[i]);
                }
            }
        }

        SDL_RenderPresent(renderer);

        if(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
            {
                quit = true;
                break;
            }
            UpdatePlayer = !(event.type == SDL_WINDOWEVENT);
            if(event.type == SDL_KEYDOWN)
            {
                if(event.key.keysym.sym == SDLK_ESCAPE)
                {
                    pauseType = (pauseType == 0? 1 : 0);
                }
            }
            if(event.button.button == SDL_BUTTON_LEFT)
            {
                if(pauseType == 1)
                {
                    for(int i = 0; i < Buttons1.size(); i++)
                    {
                        if(pauseType == 1 && Point_Collide(Buttons1[i]->object, MousePos) && SinceLastSelect.Elapsed() >= SelectCoolDown)
                        {
                            SinceLastSelect.Start();
                            if(Buttons1[i]->text == "Quit")
                            {
                                quit = true;
                            }
                            else if(Buttons1[i]->text == "Resume")
                            {
                                pauseType = 0;
                            }
                            else if(Buttons1[i]->text == "Options")
                            {
                                pauseType = 2;
                            }
                        }
                    }
                }
                else if(pauseType == 2)
                {
                    for(int i = 0; i < Buttons2.size(); i++)
                    {
                        if(pauseType == 2 && Point_Collide(Buttons2[i]->object, MousePos) && SinceLastSelect.Elapsed() >= SelectCoolDown)
                        {
                            SinceLastSelect.Start();
                            if(Buttons2[i]->text == "FullScreen")
                            {
                                SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                            }
                            else if(Buttons2[i]->text == "Windowed")
                            {
                                SDL_SetWindowFullscreen(window, 0);
                            }
                            else if(Buttons2[i]->text == "Back")
                            {
                                pauseType = 1;
                            }
                        }
                    }
                }
            }
        }

        if(UpdatePlayer && pauseType == 0)
            Player.Update(deltaTime, Map, Contorller);

        if(Player.object.Position.y < 0)
        {
            MapNum ++;
            Player.object.Position.y = WINDOW_HEIGHT - Player.object.Scale.y;
            Map = GetMap(MapNum, &Player.RespawnPoint);
            Player.Last_Respawn.Start();
        }
        if(Player.object.Position.y > WINDOW_HEIGHT+1)
        {
            MapNum --;
            Player.object.Position.y = 0;
            Player.Last_Respawn.Start();
            Map = GetMap(MapNum, nullptr);
        }
    }
    // Save(MapNum, Player.RespawnPoint);
    SDL_Quit();
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_GameControllerClose(Contorller);
    return 0;
}