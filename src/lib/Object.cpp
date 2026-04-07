#include <Mine/Structs.hpp>

Object::Object(int Class, Vector2 Position, Vector2 Scale, SDL_Color Color, SDL_Renderer *renderer)
{
    this->Class = Class;
    this->Position = Position;
    this->Scale = Scale;
    this->Color = Color;
    this->renderer = renderer;
}
Object::Object() : Object(-1, Vector2(), Vector2(), {0, 0, 0, 0}, nullptr) {}

void Object::Render()
{
    SDL_Rect r;
    r.x = this->Position.x;
    r.y = this->Position.y;
    r.w = this->Scale.x;
    r.h = this->Scale.y;
    SDL_SetRenderDrawColor(this->renderer, this->Color.r, this->Color.g, this->Color.b, this->Color.a);
    SDL_RenderFillRect(renderer, &r);
}
void Object::Update(Player *player)
{
    Object::Render();
    player->Update();
}