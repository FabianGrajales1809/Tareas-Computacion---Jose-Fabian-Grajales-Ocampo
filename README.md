# JOSÉ FABIÁN GRAJALES OCAMPO

Este es el repositorio donde subiré las tareas del curso Computación
impartido por el Dr. Cuauhtemoc Mancillas López.


## Descripción
Tarea 1: Este programa consiste en la multiplicación de 2 números de 128 bits
usando la función _mulx_u64 de intel intrinsics guide con la biblioteca #include <immintrin.h> 

Tarea 2: Este programa utiliza una lista enlazada para implementar el funcionamiento de una FIFO (Cola)
(el primero en entrar es el primero en salir) y una LIFO (Pila) (el último en entrar es el primero en salir) 
almacenando datos básicos de personas.


Tarea 3: Este programa evalúa un polinomio utilizando el Método de Horner. 
Compara el rendimiento de una versión secuencial tradicional contra una versión vectorizada 
utilizando Intel Intrinsics (AVX) adaptada para variables de punto flotante simple (procesando 8 elementos a la vez).

Tarea 4: Este programa implementa una estructura de datos de Tabla Hash utilizando el método de encadenamiento separado 
mediante listas enlazadas para gestionar las colisiones.

Tarea 5: Este programa implementa un Algoritmo Genético (Evolutivo) utilizando operaciones a nivel de bits sobre enteros de 64 bits para encontrar el mínimo global de la función de Rastrigin de dos variables.

Tarea 6: Este programa implementa el algoritmo de compresión de Huffman en Python. Está dividido en dos scripts independientes (uno para comprimir y otro para descomprimir) e implementa un formato de archivo propio que guarda la tabla de frecuencias en una cabecera (header) usando JSON para reconstruir el árbol de manera autónoma.

Tarea 7: Este programa adapta el algoritmo de compresión y descompresión de Huffman a Cython.

Tarea 8: Este programa implementa el cálculo del producto punto entre dos vectores de punto flotante simple en C (`Tarea8.c`) utilizando Intel Intrinsics (AVX2 y FMA) de la biblioteca `#include <immintrin.h>` (`_mm256_setzero_ps`, `_mm256_loadu_ps`, `_mm256_fmadd_ps` y `_mm256_storeu_ps`) para procesar 8 elementos de manera simultánea. El código se compila como una biblioteca compartida (`Tarea8.so`) y se manda llamar desde Python (`Tarea8.py`) mediante la biblioteca `ctypes`, validando su exactitud y comparando su tiempo de ejecución contra una versión en Python puro.

Proyecto Final (Pokémon Tower Defense): Este programa implementa un videojuego tipo Tower Defense en C++ utilizando OpenGL moderno (3.3 Core), GLFW, GLEW, GLM y `stb_image.h` para el renderizado de sprites PNG con transparencia. El código está estructurado de forma modular (`Entities`, `Shaders`, `Textures` y `Map`) y cuenta con un mapa de cuadrícula de 12x16 celdas con doble ruta, 3 líneas evolutivas de Pokémon iniciales (Planta, Fuego y Agua) con 3 etapas cada una, 8 tipos de enemigos del Team Rocket con velocidades y resistencias diferenciadas, y una máquina de estados (`MENU`, `PLAYING`, `GAMEOVER` y `VICTORY`) a lo largo de 12 oleadas progresivas.

## Compilación

    *Tarea 1:
        gcc -o Tarea1.o Tarea1.c -mbmi2
        ./Tarea1.o
    *Tarea 2:
        gcc -o Tarea2.o Tarea2.c
        ./Tarea2.o
    *Tarea 3:
        g++ Tarea3.cpp -O3 -mavx -mavx2 -o Tarea3
        ./Tarea3
     *Tarea 4:
        gcc -o Tarea4.o Tarea4.c
        ./Tarea4.o 
    *Tarea 5:
        gcc Tarea5.c -o Tarea5 -lm
        ./Tarea5
    *Tarea 6:
        python3 Tarea6_comprimir.py
        python3 Tarea6_descomprimir.py
        
    *Tarea 7:
        cython --embed -3 Tarea7_comprimir.pyx
        gcc Tarea7_comprimir.c -o Tarea7_comprimir $(python3-config --cflags --embed) $(python3-config --ldflags --embed)
        ./Tarea7_comprimir
        
        cython --embed -3 Tarea7_descomprimir.pyx
        gcc Tarea7_descomprimir.c -o Tarea7_descomprimir $(python3-config --cflags --embed) $(python3-config --ldflags --embed)
        ./Tarea7_descomprimir
    
    *Tarea 8:
        gcc -O3 -mavx2 -mfma -shared -fPIC Tarea8.c -o Tarea8.so
        python3 Tarea8.py

    *Proyecto Final:
        mkdir -p build && cd build
        cmake ..
        make
        ./tower_defense
