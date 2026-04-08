#define SDL_MAIN_HANDLED
#include <SDL2/SDL_image.h>
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <string>
#include <Mine/Funcs.hpp>
#include <Mine/Structs.hpp>

using namespace std;

bool operator == (SDL_Color a, SDL_Color b)
{
    return (a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a);
}

vector<Object> GetMap(char *File)
{
    SDL_Surface *image = IMG_Load(File);
    float width = 20;

    vector<Object> map;
    for(int i = 0; i < image->w; i++)
    {
        for(int j = 0; j < image->h; j++)
        {
            const Uint8 Bpp = image->format->BytesPerPixel;

            Uint8* pPixel = (Uint8*)image->pixels + j * image->pitch + i * Bpp;

            Uint32 PixelData = *(Uint32*)pPixel;
            SDL_Color color;
            SDL_GetRGBA(PixelData, image->format, &color.r, &color.g, &color.b, &color.a);
            if(color.a != 0)
            {
                // map.push_back(Object{"Wall", Vector2{i*width, j*width}, Vector2{width, width}, SDL_Color{35, 25, 30, 255}});

                if(color == SDL_Color{255, 255, 255, 255})
                {
                    map.push_back(Object{0, Vector2{i*width, (j*width)-width}, Vector2{width, width}, SDL_Color{35, 25, 30, 255}, nullptr});
                }
                else if(color == SDL_Color{0, 0, 0, 255})
                {
                    map.push_back(Object{1, Vector2{i*width, (j*width)-width}, Vector2{width, width}, SDL_Color{35, 25, 30, 255}, nullptr});
                }
                else if(color == SDL_Color{0, 0, 255, 255})
                {
                    map.push_back(Object{2, Vector2{i*width, (j*width)-width}, Vector2{width, width}, SDL_Color{70, 120, 200, 255}, nullptr});
                }
                else if(color == SDL_Color{255, 0, 0, 255})
                {
                    map.push_back(Object{3, Vector2{i*width, (j*width)-width}, Vector2{width, width}, SDL_Color{150, 50, 50, 255}, nullptr});
                }
                else if(color == SDL_Color{0, 255, 0, 255})
                {
                    map.push_back(Object{4, Vector2{i*width, (j*width)-width}, Vector2{5, width}, SDL_Color{200, 160, 80, 255}, nullptr});
                }
                else if(color == SDL_Color{100, 100, 100, 255})
                {
                    map.push_back(Object{5, Vector2{i*width, (j*width)-width}, Vector2{width, 5}, SDL_Color{35, 25, 30, 255}, nullptr});
                }
            }
        }
    }
    SDL_FreeSurface(image);
    return map;
}

void SaveMap(vector<Object> Map, char *FileName)
{
    int length = Map.size();
    ofstream File(FileName, ios::binary);
    File.write((char*) &length, sizeof(int));
    for(int i = 0; i < length; i++)
    {
        File.write((char*) &Map[i], sizeof(Object));
    }
    File.close();
}

int main(int argc, char *argv[])
{
    // cout << argv[1] << endl << argv[2];
    SaveMap(GetMap(argv[1]), argv[2]);
    return 0;
}
