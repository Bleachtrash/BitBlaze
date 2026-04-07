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

/*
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
}*/