Building and Playing
=====
* Windows - run "make.bat main"
* !!The compiled exe, .dll files, and Media folder need to be in the same directory in order to run!!

The MakeMap Tool
=====
MakeMap is a tool designed to help with the creation of the gam maps by converting .png files into proprietary .map files.

### Usage:
* Compilation:
  - Windows - run "make.bat MakeMap"
* Usage:
  - !!The compiled exe and .dll files must be in the same directory in order to run!!
  - Run MakeMap.exe, passing in the full path to the srouce png and the desired location of the converted map file
    - (e.g. "MakeMap.exe .\Media\MapImages\Map1.png .\Media\Maps\Map1.map"
    - !!Map files must follow the naming convention "Map[number].map", with [number] being the level you wish the map to appear on!!
   

### Map png File Specifications:

png files must be 64x38 pixels in size.
Entrance to new level *MUST* line up with exit to last level. \
Levels have 1 pixel on top and bottom that is not displayed. These areas should be used for entrances and exits to levels. \
Entrances should have full or one-way platforms at the bottom. \
Each type of object has it's own color associated with it, these colors must be followed to create a working map.
**Object Color Key**
* Player respawm point - RGB(255, 255, 255, 255)
* Ground/Wall - RGB(0, 0, 0, 255)
* Water - RGB(0, 0, 255, 255)
* Lava - RGB(255, 0, 0, 255)
* Respawn point - RGB(0, 255, 0, 255)
* One-way platform - RGB(100, 100, 100, 255)
