#include <SDL.h>
#include <SDL_ttf.h>
#include <vector>
#include <fstream>
#include <iostream>
#include "Structs.h"

#pragma once
using namespace std;

float my_abs(float a)
{
    return (a > 0? a : -a);
}

float Sign(float a)
{
    if(a == 0)
    {
        return 0;
    }
    return a/my_abs(a);
}

void RenderObject(SDL_Renderer *renderer, Object obj, Vector2 CameraPos)
{
    SDL_SetRenderDrawColor(renderer, obj.Color.r, obj.Color.g, obj.Color.b, obj.Color.a);
    SDL_Rect temp;
    temp.x = obj.Position.x - CameraPos.x;
    temp.y = obj.Position.y - CameraPos.y;
    temp.w = obj.Scale.x;
    temp.h = obj.Scale.y;

    SDL_RenderFillRect(renderer, &temp);
}
void RenderObject(SDL_Renderer *renderer, Object obj)
{
    SDL_SetRenderDrawColor(renderer, obj.Color.r, obj.Color.g, obj.Color.b, obj.Color.a);
    SDL_Rect temp;
    temp.x = obj.Position.x;
    temp.y = obj.Position.y;
    temp.w = obj.Scale.x;
    temp.h = obj.Scale.y;

    SDL_RenderFillRect(renderer, &temp);
}

void RenderBox(SDL_Renderer *renderer, Box box)
{
    SDL_SetRenderDrawColor(renderer, 250, 50, 250, 255);
    SDL_Rect temp;
    temp.x = box.Position.x;
    temp.y = box.Position.y;
    temp.w = box.Scale.x;
    temp.h = box.Scale.y;

    SDL_RenderDrawRect(renderer, &temp);
}

bool Object_Collide(Object a, Object b)
{
    if(my_abs((a.Position - b.Position).Magnitude()) > 100)
    {
        return false;
    }
    return (a.Position.x + a.Scale.x > b.Position.x &&
    a.Position.x < b.Position.x + b.Scale.x &&
    a.Position.y + a.Scale.y > b.Position.y &&
    a.Position.y < b.Position.y + b.Scale.y);
}

bool Objects_Will_Collide(Object a, Object b, Vector2 Veclocity)
{
    a.Position = a.Position + Veclocity;
    if(my_abs((a.Position - b.Position).Magnitude()) > 100)
    {
        return false;
    }
    return (a.Position.x + a.Scale.x - 1 >= b.Position.x &&
    a.Position.x <= b.Position.x + b.Scale.x - 1 &&
    a.Position.y + a.Scale.y - 1 >= b.Position.y &&
    a.Position.y <= b.Position.y + b.Scale.y - 1);
}

bool Object_in_Box(Object a, Box b)
{
    return (a.Position.x + a.Scale.x - 1 > b.Position.x &&
    a.Position.x < b.Position.x + b.Scale.x - 1 &&
    a.Position.y + a.Scale.y - 1 > b.Position.y &&
    a.Position.y < b.Position.y + b.Scale.y - 1);
}
bool Object_Wont_in_Box(Object a, Box b, Vector2 Velocity)
{
    a.Position = a.Position + Velocity;
    return !Object_in_Box(a, b);
}

bool Point_Collide(Object a, Vector2 b)
{
    if(my_abs((a.Position - b).Magnitude()) > 100)
    {
        return false;
    }
    return (b.x > a.Position.x &&
    b.x < a.Position.x + a.Scale.x &&
    b.y > a.Position.y &&
    b.y < a.Position.y + a.Scale.y);
}

bool Point_Collide(Object a, Vector2_int b)
{
    // if(my_abs((a.Position - b).Magnitude()) > 100)
    // {
    //     return false;
    // }
    return (b.x > a.Position.x &&
    b.x < a.Position.x + a.Scale.x &&
    b.y > a.Position.y &&
    b.y < a.Position.y + a.Scale.y);
}

Vector2 To_Screen_Space(Vector2 Pos, Vector2 CameraPos)
{
    return Vector2{Pos - CameraPos};
}
vector<Object> GetMap(int Index)
{
    vector<Object> out;
    string MapFile = "Media/Maps/Map";
    MapFile += (char)(Index+48);
    MapFile += ".map";
    ifstream Map((char*)MapFile.c_str(), std::ios::binary);
    int Size;
    Map.read((char*)&Size, sizeof(int));
    for(int i = 0; i < Size; i++)
    {
        Object temp;
        Map.read((char*)&temp, sizeof(Object));
        if(temp.Class == 0)
        {
            continue;
        }
        else
            out.push_back(temp);
    }
    Map.close();
    return out;
}

vector<Object> GetMap(int Index, Vector2 *PlayerRespawn)
{
    vector<Object> out;
    string MapFile = "Media/Maps/Map";
    MapFile += (char)(Index+48);
    MapFile += ".map";
    ifstream Map((char*)MapFile.c_str(), std::ios::binary);
    int Size;
    Map.read((char*)&Size, sizeof(int));
    for(int i = 0; i < Size; i++)
    {
        Object temp;
        Map.read((char*)&temp, sizeof(Object));
        if(temp.Class == 0)
        {
            if(PlayerRespawn != nullptr)
                *PlayerRespawn = temp.Position;
            continue;
        }
        else
            out.push_back(temp);
    }
    Map.close();
    return out;
}

Textbox Create_Textbox(Object object, char* file, SDL_Color color, int size, char* text)
{
    Textbox out;
    out.object = object;
    out.font_file = file;
    out.font_color = color;
    out.size = size;
    out.text = text;

    return out;
}

void Render_Textbox(SDL_Renderer *renderer, Textbox *textbox)
{
    TTF_Font *tempFont = TTF_OpenFont(textbox->font_file, textbox->size);
    textbox->Text_Surface = TTF_RenderText_Solid_Wrapped(tempFont, textbox->text, textbox->font_color, textbox->object.Scale.x);
    textbox->Text_Texture = SDL_CreateTextureFromSurface(renderer, textbox->Text_Surface);
    SDL_Rect Dest = {(int)(textbox->object.Position.x + (textbox->object.Scale.x - textbox->Text_Surface->w)/2), (int)(textbox->object.Position.y + (textbox->object.Scale.y - textbox->Text_Surface->h)/2), textbox->Text_Surface->w, textbox->Text_Surface->h};

    RenderObject(renderer, textbox->object);
    SDL_RenderCopy(renderer, textbox->Text_Texture, nullptr, &Dest);
    SDL_FreeSurface(textbox->Text_Surface);
    SDL_DestroyTexture(textbox->Text_Texture);
    TTF_CloseFont(tempFont);
}

void Save(int MapIndex, Vector2 RespawnPoint)
{
    ofstream File("./Media/Save.sav", ios::binary);
    File.write((char*) &MapIndex, sizeof(int));
    File.write((char*) &RespawnPoint, sizeof(Vector2));
    File.close();
}

bool Load_Save(int *MapIndex, Vector2 *RespawnPoint)
{
    ifstream File("./Media/Save.sav", ios::binary);
    int TempIndex;
    Vector2 TempPoint;
    if(!File.is_open())
    {
        return false;
    }
    File.read((char*) &TempIndex, sizeof(int));
    File.read((char*) &TempPoint, sizeof(Vector2));
    File.close();

    *MapIndex = TempIndex;
    *RespawnPoint = TempPoint;
    return true;
}