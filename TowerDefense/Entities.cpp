#include "Entities.h"

GameState currentState = MENU;
int selectedStarter = 0; // 1=Planta, 2=Fuego, 3=Agua

int playerCoins = INITIAL_COINS;
int baseHealth = INITIAL_BASE_HEALTH;

int currentWave = 1;
int enemiesSpawned = 0;
bool allWavesSpawned = false;
