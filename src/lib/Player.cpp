#include <Mine/Structs.hpp>

bool PointCollide(Object, Vector2);
int sign(float);

Player::Player(Object *object) : Object(*object)
{
    friction = 0.35;
    air_friction = 0.35;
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
    LAST = NOW;
    NOW = SDL_GetPerformanceCounter();
    deltaTime = (float)((NOW-LAST)*100 / (double)(SDL_GetPerformanceFrequency()));
    deltaTime *= deltaTime<5;
    
    Player::Render();

    move_dir = Vector2();
    Acceleration.y = gravity;
    fall_cap = 8;
    jump_speed = 5.3;
    float used_friction = friction;

    if(swimming)
    {
        used_friction = 0.8;
        fall_cap = 0.7;
        jump_speed = 4.8;
    }

    // Input stuff
    if((SDL_GetKeyboardState(0)[SDL_SCANCODE_A] || SDL_GetKeyboardState(0)[SDL_SCANCODE_LEFT]))
    {
        move_dir.x -= 1;
    }
    if((SDL_GetKeyboardState(0)[SDL_SCANCODE_D] || SDL_GetKeyboardState(0)[SDL_SCANCODE_RIGHT]))
    {
        move_dir.x += 1;
    }
    if(move_dir.x == 0)
        can_move = true;
    // Jumping
    if((SDL_GetKeyboardState(0)[SDL_SCANCODE_W] || SDL_GetKeyboardState(0)[SDL_SCANCODE_UP]) && can_move)
    {
        if(Velocity.y < 0)
            Acceleration.y = 0.3;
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
            if(grounded)
            {
                Velocity.y = -jump_speed;
                grounded = false;
            }
        }
        jump_pressed = true;
    }
    else
        jump_pressed = false;

    
    move_dir = move_dir.Normalized();

    if(walled == move_dir.x && walled != 0 && Velocity.y >= 0)
    {
        fall_cap = 0.6;
        if(Velocity.y > fall_cap)
        {
            Velocity.y = fall_cap;
        }
    }

    Velocity.y += Acceleration.y*deltaTime;
    Velocity.x += Acceleration.x*move_dir.x*deltaTime*can_move;
    // Velocity.x *= move_dir.x;
    if(Velocity.y > fall_cap)
        Velocity.y = fall_cap;
    if(grounded)
        Velocity.x -= Velocity.x*used_friction*deltaTime;
    else
        Velocity.x -= Velocity.x*air_friction*deltaTime;

    Position += Velocity*deltaTime;

    if(last_walled.Elapsed() > 100)
        walled = 0;
    if(last_grounded.Elapsed() > 50)
        grounded = false;
    swimming = false;
}

void Player::OnCollide(Object obj)
{
    if(obj.Class == Object::Type::WATER)
    {
        swimming = true;
        grounded = true;
        return;
    }
    if(obj.Class == Object::Type::RESPAWNER)
    {
        respawn_point = obj.Position;
        return;
    }

    // Check if colliding on sides...
    if((PointCollide(obj, Position+Vector2{-1, 1}) || PointCollide(obj, Position+Vector2{-1, Scale.y/2}) || PointCollide(obj, Position+Vector2{-1, Scale.y-1})) && Velocity.x < 0
        || (PointCollide(obj, Position+Vector2{Scale.x+1, 1}) || PointCollide(obj, Position+Vector2{Scale.x+1, Scale.y/2}) || PointCollide(obj, Position+Vector2{Scale.x+1, Scale.y-1})) && Velocity.x > 0)
    {
        if(obj.Class != Object::Type::LAVA && obj.Class != Object::Type::ONE_WAY)
        {
            Position.x = Position.x-Velocity.x*deltaTime;
            walled = sign(Velocity.x);
            Velocity.x = 0;
            last_walled.Start();
        }
    }
    // Check if colliding on bottom
    if(PointCollide(obj, Position+Vector2{1, Scale.y+1}) || PointCollide(obj, Position+Vector2{Scale.x-1, Scale.y+1}))
    {
        if(Velocity.y > 0 && obj.Class != Object::Type::LAVA)
        {
            Position.y = Position.y-Velocity.y*deltaTime;
            Velocity.y = 0;
            grounded = true;
            last_grounded.Start();
        }
    }
    // Check if colliding on top
    if(PointCollide(obj, Position+Vector2{1, -1}) || PointCollide(obj, Position+Vector2{Scale.x-1, -1}))
    {
        if(obj.Class == Object::Type::LAVA)
        {
            Position = respawn_point;
            can_move = false;
            return;
        }
        if(obj.Class == Object::Type::ONE_WAY)
            return;
        if(Velocity.y > 0)
            return;
        Position.y = Position.y-Velocity.y*deltaTime;
        Velocity.y = 0;
    }
}