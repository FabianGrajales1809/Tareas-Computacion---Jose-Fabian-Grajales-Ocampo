#pragma once
#include "Entities.h"

extern unsigned int texPlanta[3];
extern unsigned int texFuego[3];
extern unsigned int texAgua[3];
extern unsigned int texRocket[NUM_ROCKET_TYPES];

unsigned int loadTexture(const char* path);
void initAllTextures();
void deleteAllTextures();
