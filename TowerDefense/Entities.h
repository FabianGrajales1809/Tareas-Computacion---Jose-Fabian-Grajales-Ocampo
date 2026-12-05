#pragma once
#include <glm/glm.hpp>

// Constantes generales del tablero
const float PI = 3.14159265359f;
const int ROWS = 12;
const int COLS = 16;
const float CELL_SIZE = 50.0f;

// Costos y configuración de oleadas
// Costos y configuración de oleadas
const int INITIAL_COINS = 50;
const int INITIAL_BASE_HEALTH = 10;

const int TOWER_COST = 15;
const int UPGRADE_LVL2_COST = 30;
const int UPGRADE_LVL3_COST = 60;
const int maxEnemiesPerWave = 10;
const int NUM_ROCKET_TYPES = 8;
const int MAX_WAVES = 12;

// Máquina de estados
enum GameState { MENU, PLAYING, GAMEOVER, VICTORY };

// Estructuras de entidades
struct Enemy {
    glm::vec2 gridPos;
    int currentWaypoint;
    float speed;
    int health;
    int sides;
    int type; // 0=Meowth, 1=Ekans, 2=Koffing, 3=Wobbuffet
    int pathIndex;
};

struct Tower {
    glm::vec2 gridPos;
    float range;
    float cooldown;
    float timeSinceLastFire;
    int level;
    int damage;
};

struct Projectile {
    glm::vec2 pos;
    glm::vec2 target;
    float speed;
    int damage;
};

// Variables globales de estado de la partida
extern GameState currentState;
extern int selectedStarter;
extern int playerCoins;
extern int baseHealth;
extern int currentWave;
extern int enemiesSpawned;
extern int currentWave;
extern int enemiesSpawned;
extern bool allWavesSpawned;
