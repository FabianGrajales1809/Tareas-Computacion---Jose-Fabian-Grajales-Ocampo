#define STB_IMAGE_IMPLEMENTATION // Activo la implementación de stb_image aquí (solo se hace en un .cpp para evitar errores de compilación)
#include "stb_image.h"

#include "Textures.h"
#include <GL/glew.h>
#include <iostream>

// Arreglos donde guardo los IDs de las texturas cargadas en la tarjeta gráfica
unsigned int texPlanta[3], texFuego[3], texAgua[3];
unsigned int texRocket[NUM_ROCKET_TYPES];

// Función auxiliar para cargar un archivo PNG y convertirlo en una textura de OpenGL
unsigned int loadTexture(const char* path) {
    unsigned int textureID;
    glGenTextures(1, &textureID);            // Genero un ID nuevo para la textura
    glBindTexture(GL_TEXTURE_2D, textureID); // La enlazo como textura 2D activa

    // Uso GL_NEAREST para mantener el estilo pixel art nítido y que no se vea borroso al escalar los sprites
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int w, h, c;
    // Cargo la imagen desde disco forzando 4 canales (RGBA) para respetar el fondo transparente del PNG
    unsigned char* data = stbi_load(path, &w, &h, &c, 4);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data); // Subo los píxeles a la GPU
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Aviso: No se pudo cargar " << path << std::endl;
    }
    stbi_image_free(data); // Libero la memoria RAM porque la imagen ya quedó guardada en la GPU
    return textureID;
}

// Cargo todos los sprites de los iniciales y del Team Rocket al iniciar el juego
void initAllTextures() {
    // No volteo verticalmente las imágenes porque mi cámara 2D tiene el origen (0,0) arriba a la izquierda
    stbi_set_flip_vertically_on_load(false);

    // Línea evolutiva de Planta (Bulbasaur, Ivysaur, Venusaur)
    texPlanta[0] = loadTexture("planta1.png");
    texPlanta[1] = loadTexture("planta2.png");
    texPlanta[2] = loadTexture("planta3.png");

    // Línea evolutiva de Fuego (Charmander, Charmeleon, Charizard)
    texFuego[0] = loadTexture("fuego1.png");
    texFuego[1] = loadTexture("fuego2.png");
    texFuego[2] = loadTexture("fuego3.png");

    // Línea evolutiva de Agua (Squirtle, Wartortle, Blastoise)
    texAgua[0] = loadTexture("agua1.png");
    texAgua[1] = loadTexture("agua2.png");
    texAgua[2] = loadTexture("agua3.png");

    // Sprites de los 8 enemigos del Team Rocket
    texRocket[0] = loadTexture("meowth.png");    // Rápido
    texRocket[1] = loadTexture("ekans.png");     // Estándar
    texRocket[2] = loadTexture("koffing.png");   // Estándar
    texRocket[3] = loadTexture("zubat.png");     // Muy rápido, poca vida
    texRocket[4] = loadTexture("wobbuffet.png"); // Tanque, lento
    texRocket[5] = loadTexture("arbok.png");     // Élite equilibrado (oleada 3+)
    texRocket[6] = loadTexture("weezing.png");   // Tanque pesado (oleada 5+)
    texRocket[7] = loadTexture("persian.png");   // Jefe rápido y resistente (oleada 7+)
}

// Limpio todas las texturas de la memoria de la GPU antes de cerrar el programa
void deleteAllTextures() {
    for (int i = 0; i < NUM_ROCKET_TYPES; i++) {
        glDeleteTextures(1, &texRocket[i]);
    }
    
    for (int i = 0; i < 3; i++) {
        glDeleteTextures(1, &texPlanta[i]);
        glDeleteTextures(1, &texFuego[i]);
        glDeleteTextures(1, &texAgua[i]);
    }
    for (int i = 0; i < 4; i++) {
        glDeleteTextures(1, &texRocket[i]);
    }
}
