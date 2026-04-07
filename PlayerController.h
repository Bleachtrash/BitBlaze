#include <SDL.h>
#include <SDL_gamecontroller.h>
#include "Structs.h"
#include "Funcs.h"
#include <iostream>

#pragma once
struct PlayerController
{
    Object object;
    float Acceleration = 1.2;
    float Gravity;
    float Friction;
    // float AirFriction = 0.25; // For js
    float AirFriction = 0.4;
    float FallCap;
    float JumpSpeed = 5.3;
    Vector2 MoveDir = {0, 0};
    Vector2 Veclocity = {0, 0};
    Vector2 DeltaVel = {0, 0};
    Vector2 RespawnPoint;
    bool Grounded = 0;
    bool Jump_Pressed = false;
    bool Swimming;
    int Walled = 0;
    Timer Last_Grounded;
    Timer Last_Walled;
    Timer Last_Respawn;

    void Update(float deltaTime, std::vector<Object> Collisions, SDL_GameController *Controller)
    {
        MoveDir = {0, 0};
        Gravity = 0.52;
        FallCap = 8;
        // Friction = 0.3; // For js
        Friction = 0.35;
        if(SDL_GetKeyboardState(0)[SDL_SCANCODE_A] || SDL_GetKeyboardState(0)[SDL_SCANCODE_LEFT] ||
           SDL_GameControllerGetButton(Controller, SDL_CONTROLLER_BUTTON_DPAD_LEFT) || SDL_GameControllerGetAxis(Controller, SDL_CONTROLLER_AXIS_LEFTX) < -8000)
        {
            MoveDir.x += -1;
        }
        if(SDL_GetKeyboardState(0)[SDL_SCANCODE_D] || SDL_GetKeyboardState(0)[SDL_SCANCODE_RIGHT] ||
           SDL_GameControllerGetButton(Controller, SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || SDL_GameControllerGetAxis(Controller, SDL_CONTROLLER_AXIS_LEFTX) > 8000)
        {
            MoveDir.x += 1;
        }

        if(SDL_GetKeyboardState(0)[SDL_SCANCODE_W] || SDL_GetKeyboardState(0)[SDL_SCANCODE_UP] || SDL_GameControllerGetButton(Controller, SDL_CONTROLLER_BUTTON_A))
        {
            Gravity = 0.3;
            if(!Jump_Pressed)
            {
                if(Walled && !Grounded)
                {
                    if(Walled ==  MoveDir.x)
                    {
                        Veclocity = {6.0f * -Walled, -(JumpSpeed)};
                    }
                    else
                    {
                        Veclocity = {2.0f * -Walled, -(JumpSpeed + 1)};
                    }
                    Walled = 0;
                }
                if(Grounded)
                {
                    Veclocity.y = -JumpSpeed;
                    Grounded = false;             
                }
            }
            Jump_Pressed = true;
        }
        else
        {
            Jump_Pressed = false;
        }
        if(SDL_GetKeyboardState(0)[SDL_SCANCODE_R])
        {
            object.Position = RespawnPoint;
        }
        
        MoveDir = MoveDir.Normalized();

        if(Walled == MoveDir.x && Walled != 0 && Veclocity.y >= 0)
        {
            FallCap = 0.6;
            if(Veclocity.y > FallCap)
            {
                Veclocity.y = FallCap;
            }
        }
        if(Swimming)
        {
            // Friction = 0.4; // For js
            Friction = 0.6;
            Gravity = 0.2;
        }
        if(Last_Respawn.Elapsed() > 200)
            Veclocity.x += MoveDir.x*Acceleration*deltaTime;
        if(Veclocity.y <= FallCap)
            Veclocity.y += Gravity*deltaTime;
        if(Grounded)
            Veclocity.x = Veclocity.x - Veclocity.x*Friction*deltaTime;
        else
            Veclocity.x = Veclocity.x - Veclocity.x*AirFriction*deltaTime;

        if(Swimming)
        {
            Veclocity.y -= Veclocity.y * 0.05*deltaTime;
            Swimming = false;
        }

        DeltaVel = Veclocity*deltaTime;
        Collision_Stuff(Collisions);
        object.Position = object.Position + Veclocity*deltaTime;
    }

    void Collision_Stuff(std::vector<Object> Collisions)
    {
        if(Last_Grounded.Elapsed() >= 60)
        {
            Grounded = false;
        }
        if(Last_Walled.Elapsed() >= 100)
        {
            Walled = 0;
        }
        for(int i = 0; i < Collisions.size(); i++)
        {
            if(Point_Collide(Collisions[i], Vector2{object.CenterPos().x, object.CenterPos().y + object.Scale.y/2 + 1}) && Collisions[i].Class != 3 && Collisions[i].Class != 4)
            {
                Last_Grounded.Start();
                Grounded = true;
            }
            if(Point_Collide(Collisions[i], Vector2{object.CenterPos().x + (object.Scale.x/2 + 1), object.CenterPos().y}) && Collisions[i].Class == 1)
            {
                Last_Walled.Start();
                Walled = 1;
            }
            if(Point_Collide(Collisions[i], Vector2{object.CenterPos().x - (object.Scale.x/2 + 1), object.CenterPos().y}) && Collisions[i].Class == 1)
            {
                Last_Walled.Start();
                Walled = -1;
            }
            if(Objects_Will_Collide(object, Collisions[i], Vector2{DeltaVel.x, 0}))
            {
                if(Collisions[i].Class == 1)
                {
                    Veclocity.x = 0;
                    object.Position.x -= DeltaVel.x; // Get rid of for js
                }
            }
            if(Objects_Will_Collide(object, Collisions[i], Vector2{0, DeltaVel.y}))
            {
                if(Collisions[i].Class == 1 || (Collisions[i].Class == 5 && Veclocity.y > 0 && object.Position.y + (object.Scale.y-1) <= Collisions[i].Position.y))
                {
                    Veclocity.y = 0;
                    object.Position.y -= DeltaVel.y; // Get rid of for js
                }
            }
            if(Point_Collide(Collisions[i], object.CenterPos()))
            {
                if(Collisions[i].Class == 2)
                {
                    Swimming = true;
                }
                if(Collisions[i].Class == 3)
                {
                    object.Position = RespawnPoint;
                    Veclocity = {0, 0};
                    Last_Respawn.Start();
                    SDL_ResetKeyboard();
                }
                if(Collisions[i].Class == 4)
                {
                    RespawnPoint = Collisions[i].CenterPos();
                    Collisions[i].Color.a = 255;
                }
            }
        }
    }
};