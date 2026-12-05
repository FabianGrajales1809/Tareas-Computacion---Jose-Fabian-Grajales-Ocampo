#pragma once // Evita que este archivo se incluya más de una vez al compilar

#include <vector>
#include <glm/glm.hpp>
#include "Entities.h" // Traigo mis estructuras (Enemy, Tower, Projectile) y las constantes del tablero (ROWS, COLS)

// Declaración adelantada para reconocer el puntero de ventana sin tener que incluir toda la librería de GLFW aquí
struct GLFWwindow;

// Variables globales compartidas que están definidas realmente en Map.cpp (uso extern para evitar errores de duplicación)
extern std::vector<std::vector<glm::vec2>> paths; // Rutas con los puntos de giro de los enemigos
extern int mapGrid[ROWS][COLS];                    // Matriz del tablero (césped, camino y evoluciones)
extern std::vector<Tower> towers;                  // Lista dinámica de mis Pokémon colocados en el mapa

// Prototipos de las funciones implementadas en Map.cpp para que main.cpp pueda llamarlas
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void resetGame(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles, float& timeSinceLastSpawn);
