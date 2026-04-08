@echo off
g++ -w main.cpp src/lib/*.cpp -o main -I./src/include -L. -static-libgcc -static-libstdc++ -lsdl2main -lsdl2 -lsdl2_image -lsdl2_ttf

if errorlevel 1 goto ERROR
if [%1] == [-r] main.exe 
exit /b 0

:ERROR
cmd /k
exit /b 1