#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Textures.h"
#include <GL/glew.h>
#include <iostream>

unsigned int texPlanta[3], texFuego[3], texAgua[3];
unsigned int texRocket[NUM_ROCKET_TYPES];

unsigned int loadTexture(const char* path) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int w, h, c;
    unsigned char* data = stbi_load(path, &w, &h, &c, 4);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Aviso: No se pudo cargar " << path << std::endl;
    }
    stbi_image_free(data);
    return textureID;
}

void initAllTextures() {
    stbi_set_flip_vertically_on_load(false);

    texPlanta[0] = loadTexture("planta1.png");
    texPlanta[1] = loadTexture("planta2.png");
    texPlanta[2] = loadTexture("planta3.png");

    texFuego[0] = loadTexture("fuego1.png");
    texFuego[1] = loadTexture("fuego2.png");
    texFuego[2] = loadTexture("fuego3.png");

    texAgua[0] = loadTexture("agua1.png");
    texAgua[1] = loadTexture("agua2.png");
    texAgua[2] = loadTexture("agua3.png");

    texRocket[0] = loadTexture("meowth.png");    // Rápido
    texRocket[1] = loadTexture("ekans.png");     // Estándar
    texRocket[2] = loadTexture("koffing.png");   // Estándar
    texRocket[3] = loadTexture("zubat.png");     // Muy rápido, poca vida
    texRocket[4] = loadTexture("wobbuffet.png"); // Tanque, lento
    texRocket[5] = loadTexture("arbok.png");     // Élite equilibrado (oleada 3+)
    texRocket[6] = loadTexture("weezing.png");   // Tanque pesado (oleada 5+)
    texRocket[7] = loadTexture("persian.png");   // Jefe rápido y resistente (oleada 7+)
}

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
