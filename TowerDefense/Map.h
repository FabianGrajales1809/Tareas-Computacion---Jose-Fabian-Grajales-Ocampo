#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Entities.h"

struct GLFWwindow;

extern std::vector<std::vector<glm::vec2>> paths;
extern int mapGrid[ROWS][COLS];
extern std::vector<Tower> towers;

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void resetGame(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles, float& timeSinceLastSpawn);
