#pragma once // Evita que este archivo se incluya más de una vez al compilar

// Vertex Shader: se encarga de calcular la posición de cada vértice en pantalla y pasar las coordenadas UV de la textura.
// Uso "const char* const" para poder definirlo directo en el .h sin que el compilador marque error de símbolo duplicado.
const char* const vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"       // Atributo 0: posición (X, Y, Z) del vértice
    "layout (location = 1) in vec2 aTexCoord;\n"  // Atributo 1: coordenadas de textura (U, V)
    "out vec2 TexCoord;\n"                        // Variable de salida que le mando al Fragment Shader
    "uniform mat4 model;\n"                       // Matriz para mover y escalar cada celda, Pokémon o enemigo
    "uniform mat4 projection;\n"                  // Matriz de proyección ortográfica 2D (cámara en píxeles)
    "void main()\n"
    "{\n"
    "   gl_Position = projection * model * vec4(aPos, 1.0);\n" // Transformo el vértice a coordenadas finales de pantalla
    "   TexCoord = aTexCoord;\n"                                // Paso las coordenadas UV sin modificar
    "}\0";

// Fragment Shader: decide el color final de cada píxel que se dibuja en la ventana.
const char* const fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"                       // Color RGBA final del píxel
    "in vec2 TexCoord;\n"                         // Coordenadas UV recibidas desde el Vertex Shader
    "uniform sampler2D texture1;\n"               // Textura PNG cargada (sprites de Pokémon o Team Rocket)
    "uniform vec3 cellColor;\n"                   // Color sólido RGB (para el césped, arena, bordes o proyectiles)
    "uniform bool useTexture;\n"                  // Interruptor para alternar entre dibujar imagen o color sólido
    "void main()\n"
    "{\n"
    "   if(useTexture)\n"
    "       FragColor = texture(texture1, TexCoord);\n" // Si está activo, pinto el píxel usando el sprite PNG
    "   else\n"
    "       FragColor = vec4(cellColor, 1.0f);\n"       // Si no, pinto el color sólido con opacidad completa
    "}\0";
