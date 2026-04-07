@echo off
emcc -s USE_SDL=2 -s USE_SDL_IMAGE=2 -s SDL2_IMAGE_FORMATS="['png']" -w %1.cpp -o ./Build/index.js -I src/include -L src/lib -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf --embed-file=./Media/Maps
