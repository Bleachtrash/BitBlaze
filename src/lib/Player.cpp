#include <Mine/Structs.hpp>

bool PointCollide(Object, Vector2);
Player::Player(Object *object) : Object(*object)
{
    friction = 0.35;
    air_friction = 0.4;
    gravity = 0.52;
    fall_cap = 8;
    jump_speed = 5.3;

    Acceleration = {1.2, gravity};

    LAST = 0; 
    NOW = SDL_GetPerformanceCounter();
    deltaTime = 0;

    last_grounded.Start();
}

void Player::Update()
{
    Player::Render();
    
    move_dir = Vector2();
    gravity = 0.52;
    fall_cap = 8;
    friction = 8;

    // Input stuff
    if((SDL_GetKeyboardState(0)[SDL_SCANCODE_A] || SDL_GetKeyboardState(0)[SDL_SCANCODE_LEFT]) && can_move)
    {
        move_dir.x -= 1;
    }
    if((SDL_GetKeyboardState(0)[SDL_SCANCODE_D] || SDL_GetKeyboardState(0)[SDL_SCANCODE_RIGHT]) && can_move)
    {
        move_dir.x += 1;
    }
    if(move_dir.x == 0)
        can_move = true;
    // Jumping
    if((SDL_GetKeyboardState(0)[SDL_SCANCODE_W] || SDL_GetKeyboardState(0)[SDL_SCANCODE_UP]) && can_move)
    {
        gravity = 0.3;
        if(!jump_pressed)
        {
            if(walled & !grounded)
            {
                if(walled == move_dir.x)
                    Velocity = Vector2(6.0f*-walled, -jump_speed);
                else
                    Velocity = Vector2(2.0f*-walled, -(jump_speed+1));
            }
            walled = 0;
        }
        if(grounded)
        {
            Velocity.y = -jump_speed;
            grounded = false;
        }
        jump_pressed = true;
    }
    else
        jump_pressed = true;

    
    move_dir = move_dir.Normalized();

    if(swimming)
    {
        friction = 0.6;
        gravity = 0.2;
    }

    Velocity += Acceleration*deltaTime;
    Velocity.x *= move_dir.x;
    if(Velocity.y > fall_cap)
        Velocity.y = fall_cap;
    if(grounded)
        Velocity.x -= Velocity.x*friction*deltaTime;
    else
        Velocity.x -= Velocity.x*air_friction*deltaTime;

    Position += Velocity*deltaTime;
}

void Player::OnCollide(Object obj)
{
    // Check if colliding on sides...
    if(PointCollide(obj, Position+Vector2{-1, 1}) || PointCollide(obj, Position+Vector2{-1, Scale.y/2}) || PointCollide(obj, Position+Vector2{-1, Scale.y-1}) ||
       PointCollide(obj, Position+Vector2{Scale.x+1, 1}) || PointCollide(obj, Position+Vector2{Scale.x+1, Scale.y/2}) || PointCollide(obj, Position+Vector2{Scale.x+1, Scale.y-1}))
    {
        Position.x = Position.x-Velocity.x*deltaTime;
        Velocity.x = 0;
    }
    // Check if colliding on bottom
    if(PointCollide(obj, Position+Vector2{1, Scale.y+1}) || PointCollide(obj, Position+Vector2{Scale.x-1, Scale.y+1}))
    {
        if(obj.Class == 2)
        {
            Velocity.y = -5;
            Position.y --;
            if(Velocity.x == 0)
                Velocity.x = 1;
            Velocity.x = Velocity.x/abs(Velocity.x)*(can_move? -5 : 5);

            can_move = false;
            grounded = false;
            return;
        }
        can_move = true;
        Position.y = Position.y-Velocity.y*deltaTime;
        Velocity.y = 0;
        grounded = true;
    }
    // Check if colliding on top
    if(PointCollide(obj, Position+Vector2{1, -1}) || PointCollide(obj, Position+Vector2{Scale.x-1, -1}))
    {
        Position.y = Position.y-Velocity.y*deltaTime;
        Velocity.y = 0;
    }
}