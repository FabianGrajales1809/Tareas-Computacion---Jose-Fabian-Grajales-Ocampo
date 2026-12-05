#include "Map.h"
#include <GLFW/glfw3.h>


// Dos rutas independientes: {columna, fila}
std::vector<std::vector<glm::vec2>> paths = {
    // Camino 0 (Superior)
    {
        {0.0f, 2.0f}, {4.0f, 2.0f}, {4.0f, 4.0f}, {9.0f, 4.0f},
        {9.0f, 2.0f}, {12.0f, 2.0f}, {12.0f, 5.0f}, {15.0f, 5.0f}
    },
    // Camino 1 (Inferior)
    {
        {0.0f, 9.0f}, {4.0f, 9.0f}, {4.0f, 7.0f}, {9.0f, 7.0f},
        {9.0f, 9.0f}, {12.0f, 9.0f}, {12.0f, 6.0f}, {15.0f, 6.0f}
    }
};

// Nueva forma del mapa (0 = Césped, 1 = Arena)
int mapGrid[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {1,1,1,1,1,0,0,0,0,1,1,1,1,0,0,0},
    {0,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0},
    {0,0,0,0,1,1,1,1,1,1,0,0,1,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1},
    {0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1},
    {0,0,0,0,1,1,1,1,1,1,0,0,1,0,0,0},
    {0,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0},
    {1,1,1,1,1,0,0,0,0,1,1,1,1,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

std::vector<Tower> towers;

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;

    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    // LÓGICA DEL MENÚ
    if (currentState == MENU) {
        float third = width / 3.0f;
        if (xpos < third) selectedStarter = 1;           // Planta
        else if (xpos < third * 2) selectedStarter = 2;  // Fuego
        else selectedStarter = 3;                        // Agua

        currentState = PLAYING;
        return;
    }

    // LÓGICA DEL JUEGO
    if (currentState == PLAYING) {
        float cellSize = height / (float)ROWS;
        float offsetX = (width - (COLS * cellSize)) / 2.0f;
        float offsetY = (height - (ROWS * cellSize)) / 2.0f;
        int col = (xpos - offsetX) / cellSize;
        int row = (ypos - offsetY) / cellSize;

if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            // Nivel 1 (Fase Base): Rango 2.8, Cooldown 0.85s, Daño 3
            if (mapGrid[row][col] == 0 && playerCoins >= TOWER_COST) {
                mapGrid[row][col] = 2;
                towers.push_back({{col + 0.5f, row + 0.5f}, 2.8f, 0.85f, 0.0f, 1, 3});
                playerCoins -= TOWER_COST;
            }
            // Nivel 2 (Fase Intermedia): Rango 3.2, Cooldown 0.65s, Daño 6
            else if (mapGrid[row][col] == 2 && playerCoins >= UPGRADE_LVL2_COST) {
                for (auto& tower : towers) {
                    if (tower.gridPos.x == col + 0.5f && tower.gridPos.y == row + 0.5f) {
                        tower.level = 2;
                        tower.damage = 6;
                        tower.cooldown = 0.65f;
                        tower.range = 3.2f;
                        mapGrid[row][col] = 3;
                        playerCoins -= UPGRADE_LVL2_COST;
                        break;
                    }
                }
            }
            // Nivel 3 (Fase Final): Rango 3.6, Cooldown 0.45s, Daño 14
            else if (mapGrid[row][col] == 3 && playerCoins >= UPGRADE_LVL3_COST) {
                for (auto& tower : towers) {
                    if (tower.gridPos.x == col + 0.5f && tower.gridPos.y == row + 0.5f) {
                        tower.level = 3;
                        tower.damage = 14;
                        tower.cooldown = 0.45f;
                        tower.range = 3.6f;
                        mapGrid[row][col] = 4;
                        playerCoins -= UPGRADE_LVL3_COST;
                        break;
                    }
                }
            }
        }
    }
}
void resetGame(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles, float& timeSinceLastSpawn) {
    towers.clear();
    enemies.clear();
    projectiles.clear();

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (mapGrid[r][c] >= 2) {
                mapGrid[r][c] = 0;
            }
        }
    }

    playerCoins = INITIAL_COINS;
    baseHealth = INITIAL_BASE_HEALTH;
    currentWave = 1;
    enemiesSpawned = 0;
    allWavesSpawned = false;
    selectedStarter = 0;
    timeSinceLastSpawn = 0.0f;
    currentState = MENU;
}
