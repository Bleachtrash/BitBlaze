#include <SDL.h>
#include <SDL_ttf.h>
#include <cmath>

#pragma once

struct Vector2
{
    float x, y;

    float Magnitude()
    {
        return (sqrt(x*x + y*y));
    }
    Vector2 Normalized()
    {
        if(x == 0 && y == 0)
        {
            return Vector2{0, 0};
        }
        return Vector2{x/Magnitude(), y/Magnitude()};
    }
};
Vector2 operator +(const Vector2 a, const Vector2 b)
{
    return Vector2{a.x + b.x, a.y + b.y};
}
Vector2 operator -(const Vector2 a, const Vector2 b)
{
    return Vector2{a.x - b.x, a.y - b.y};
}
Vector2 operator *(const Vector2 a, const float b)
{
    return Vector2{a.x * b, a.y * b};
}

struct Vector2_int
{
    int x, y;
};

struct Box
{
    Vector2 Position;
    Vector2 Scale;
    void Center()
    {
        Position = Position - Scale * 0.5;
    }
    Vector2 CenterPos()
    {
        return Position + Scale * 0.5;
    }
};
/* int Class, Vector2 Position, Vector2 Scale, SDL_Color Color */
struct Object
{
    int Class;      // 1 = wall; 2 = water; 3 = lava; 4 = respawner; 5 = one-way platform
    Vector2 Position;
    Vector2 Scale;
    SDL_Color Color;
    Vector2 CenterPos()
    {
        return Position + Scale * 0.5;
    }
};

struct Timer
{
    float Start_Time;
    void Start()
    {
        Start_Time = SDL_GetTicks64();
    }
    float Elapsed()
    {
        return SDL_GetTicks64() - Start_Time;
    }
};

struct Textbox
{
    Object object;
    char* font_file;
    SDL_Color font_color;
    int size;
    char* text;
    SDL_Surface *Text_Surface;
    SDL_Texture *Text_Texture;
};