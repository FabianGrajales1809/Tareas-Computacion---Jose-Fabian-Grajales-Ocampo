#include "Map.h" // Incluyo mi cabecera donde declaré el mapa, las rutas y las funciones
#include <GLFW/glfw3.h>


// Dos rutas independientes: {columna, fila}
// Aquí defino los puntos de giro (waypoints) por donde camina el Team Rocket en cada camino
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
// Matriz del tablero: 0 = césped libre, 1 = camino, y 2, 3, 4 los uso para marcar las evoluciones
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

// Lista dinámica donde guardo todos mis Pokémon activos en el mapa
std::vector<Tower> towers;

// Función que se ejecuta cada vez que hago clic con el ratón
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return; // Solo me interesa el clic izquierdo al presionarse

    // Obtengo las coordenadas del cursor y el tamaño actual de la ventana
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    // LÓGICA DEL MENÚ
    // Divido el ancho de la pantalla en 3 tercios para detectar qué inicial elegí
    if (currentState == MENU) {
        float third = width / 3.0f;
        if (xpos < third) selectedStarter = 1;           // Planta
        else if (xpos < third * 2) selectedStarter = 2;  // Fuego
        else selectedStarter = 3;                        // Agua

        currentState = PLAYING; // Arranco la partida
        return;
    }

    // LÓGICA DEL JUEGO
    if (currentState == PLAYING) {
        // Convierto los píxeles del clic a fila y columna tomando en cuenta los márgenes de centrado
        float cellSize = height / (float)ROWS;
        float offsetX = (width - (COLS * cellSize)) / 2.0f;
        float offsetY = (height - (ROWS * cellSize)) / 2.0f;
        int col = (xpos - offsetX) / cellSize;
        int row = (ypos - offsetY) / cellSize;

        // Verifico que el clic haya caído dentro de los límites del tablero (12x16)
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            // Nivel 1 (Fase Base): Rango 2.8, Cooldown 0.85s, Daño 3
            // Si hay césped libre (0) y me alcanza el oro, coloco el Pokémon en el centro de la celda (+0.5)
            if (mapGrid[row][col] == 0 && playerCoins >= TOWER_COST) {
                mapGrid[row][col] = 2;
                towers.push_back({{col + 0.5f, row + 0.5f}, 2.8f, 0.85f, 0.0f, 1, 3});
                playerCoins -= TOWER_COST;
            }
            // Nivel 2 (Fase Intermedia): Rango 3.2, Cooldown 0.65s, Daño 6
            // Si ya hay un Pokémon base (2), lo busco en mi vector y subo sus estadísticas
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
            // Si está en fase intermedia (3), lo llevo a su evolución máxima y marco la celda con 4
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

// Función para reiniciar toda la partida cuando presiono 'R' tras ganar o perder
void resetGame(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles, float& timeSinceLastSpawn) {
    // Vacío todas las entidades activas en pantalla
    towers.clear();
    enemies.clear();
    projectiles.clear();

    // Limpio únicamente las celdas donde puse torres (>= 2) para dejar intacto el camino de arena (1)
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (mapGrid[r][c] >= 2) {
                mapGrid[r][c] = 0;
            }
        }
    }

    // Restauro los contadores iniciales y regreso a la pantalla de selección de inicial
    playerCoins = INITIAL_COINS;
    baseHealth = INITIAL_BASE_HEALTH;
    currentWave = 1;
    enemiesSpawned = 0;
    allWavesSpawned = false;
    selectedStarter = 0;
    timeSinceLastSpawn = 0.0f;
    currentState = MENU;
}
