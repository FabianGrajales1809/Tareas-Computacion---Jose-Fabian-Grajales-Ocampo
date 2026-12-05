#pragma once // Evita que este archivo de cabecera se incluya más de una vez al compilar
#include "Entities.h" // Incluyo Entities.h para poder usar la constante NUM_ROCKET_TYPES

// Arreglos globales (definidos realmente en Textures.cpp) donde guardo los IDs de las 3 evoluciones de cada inicial
extern unsigned int texPlanta[3];
extern unsigned int texFuego[3];
extern unsigned int texAgua[3];
// Arreglo global con los IDs de los sprites de los 8 enemigos del Team Rocket
extern unsigned int texRocket[NUM_ROCKET_TYPES];

// Prototipos de las funciones implementadas en Textures.cpp para cargar, inicializar y limpiar las texturas de la GPU
unsigned int loadTexture(const char* path);
void initAllTextures();
void deleteAllTextures();
