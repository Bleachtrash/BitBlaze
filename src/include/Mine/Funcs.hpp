#pragma once
#include <Mine/Structs.hpp>
#include <cmath>
#include <vector>
#include <fstream>
#include <string>

bool PointCollide(Object a, Vector2 b)
{
    if(abs((a.Position - b).Magnitude()) > 100)
    {
        return false;
    }
    return (b.x > a.Position.x &&
    b.x < a.Position.x + a.Scale.x &&
    b.y > a.Position.y &&
    b.y < a.Position.y + a.Scale.y);
}

bool ObjectCollide(Object a, Object b)
{
    if(abs((a.Position - b.Position).Magnitude()) > 100)
    {
        return false;
    }
    return (a.Position.x + a.Scale.x > b.Position.x &&
    a.Position.x < b.Position.x + b.Scale.x &&
    a.Position.y + a.Scale.y > b.Position.y &&
    a.Position.y < b.Position.y + b.Scale.y);
}

std::vector<Object> GetMap(int map_number, SDL_Renderer *renderer, Vector2 *RespawnPoint)
{
    std::vector<Object> out;
    std::string MapFile = "Media/Maps/Map";
    MapFile += std::to_string(map_number);
    MapFile += ".map";
    std::ifstream Map;
    Map.open((char*)MapFile.c_str(), std::ios::binary);
    if(!Map)
    {
        Map.open("Media/Maps/Mapx.x.map");
    }
    int Size;
    Map.read((char*)&Size, sizeof(int));
    for(int i = 0; i < Size; i++)
    {
        Object temp;
        Map.read((char*)&temp, sizeof(Object));
        temp.renderer = renderer;
        if(temp.Class == 0)
        {
            *RespawnPoint = temp.Position;
            continue;
        }
        else
            out.push_back(temp);
    }
    Map.close();
    return out;
}

int sign(float num)
{
    if(!num)
        return 0;
    return (num>0)*2-1;
}