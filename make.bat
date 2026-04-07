@echo off
g++ -w -I src/include/SDL2 -L src/lib -o %1 %1.cpp -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -Wl,-subsystem,windows my.res

if errorlevel 1 goto ERROR
if [%2] == [-r] %1.exe 
exit /b 0

:ERROR
cmd /k
exit /b 1
