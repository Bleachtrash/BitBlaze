#include <Mine/Structs.hpp>
#include <SDL2/SDL.h>

void Timer::Start()
{
    this->start_time = SDL_GetTicks64();
}
float Timer::Elapsed()
{
    return SDL_GetTicks64() - start_time;
}