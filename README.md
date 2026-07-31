# nfh-tga-viewer

# Overview
### This is a tool for viewing the og neighbors from hell .tga texture files

## Why this tool exists
This tool was made because almost all generic .tga viewers (including GIMP) fail with the neighbors from hell textures, showing weird artifacts.
The main problem is that the game's textures simply use a different pixel format convention than traditional tga textures.
Images in the tga format which have a pixel depth of 16 bits are supposed to have 5 bits for red, green, blue and 1 bit for the alpha (RGBA5551), Meanwhile the game's 16 bit textures (*the ones tested so far*) use 2 entirely different format, They use one of:

1- 5 bits for each one of red and blue, and 6 bits for green, no alpha channel (RGB565)

2- 4 bits for each one of red, green, blue and the alpha channel (RGBA4444)

## Future
I probably won't work on this much more unless i need to do so for a future NFH endeavor

## Screenshots
![nfh-tga-viewer in action](screenshots/nfh-tga.png)
