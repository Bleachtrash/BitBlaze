#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <cmath>

struct Vector2
{
    float x, y;

    Vector2(float x, float y);
    Vector2();

    float Magnitude();
    Vector2 Normalized();
    
    Vector2 operator +(const Vector2 b);
    Vector2 operator -(const Vector2 b);
    void operator +=(const Vector2 a);
    void operator -=(const Vector2 a);
    Vector2 operator *(const float b);
    Vector2 operator /(const float b);
};

struct Player;

struct Object
{
    enum Type
    {
        PLAYER,
        WALL,
        WATER,
        LAVA,
        RESPAWNER,
        ONE_WAY
    };
    Type Class;      // 1 = wall; 2 = water; 3 = lava; 4 = respawner; 5 = one-way platform (change to enum)
    Vector2 Position;
    Vector2 Scale;
    SDL_Color Color;
    SDL_Renderer *renderer;
    Object(int Class, Vector2 Position, Vector2 Scale, SDL_Color Color, SDL_Renderer *renderer);
    Object();
    void Render();
    void Update(Player *player);
};

struct Timer
{
    float start_time;
    void Start();
    float Elapsed();
};

struct Player : Object
{
    private:
        // SDL_Texture *ImageTexture;
        float friction;
        float air_friction;
        float gravity;
        float fall_cap;
        float jump_speed;

        Uint64 NOW;
        Uint64 LAST;
        float deltaTime;

        bool flip;
        bool can_move;
        bool grounded;
        bool jump_pressed;
        bool swimming;

        int walled;

        Vector2 move_dir;
        Vector2 Acceleration;
        Vector2 Velocity;

        Timer last_grounded;
        Timer last_walled;
    public:
        Vector2 respawn_point;
        Player(Object*);
        void Update();
        void OnCollide(Object obj);
};

struct Textbox : Object
{
    char* font_file;
    int size;
    char* text;
    SDL_Texture *text_texture;
};