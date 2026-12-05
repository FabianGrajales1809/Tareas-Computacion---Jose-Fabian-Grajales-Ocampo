#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <string>
#include <algorithm>

// Mis archivos de cabecera donde dividí las estructuras, shaders, texturas y el mapa
#include "Entities.h"
#include "Shaders.h"
#include "Textures.h"
#include "Map.h"

int main() {
    // inicialización de Ventana y OpenGL
#ifdef GLFW_PLATFORM_X11
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11); // Forzar X11 en Linux para evitar problemas con Wayland
#endif
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // Usamos OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1024, 768, "Tower Defense | SELECCIONA TU POKEMON", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSetMouseButtonCallback(window, mouse_button_callback); // Conecto los clics del ratón con la función de Map.cpp

    glewExperimental = GL_TRUE;
    glewInit();

    // Activo transparencias para que los sprites PNG no salgan con fondo negro
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // compilar Shaders
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Uno ambos shaders en un programa listo para usar
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Crear Memoria Gráfica Base (Cuadrado con UV)
    // Primeros 3 valores = posición (X,Y,Z), últimos 2 = coordenadas de textura (U,V)
    float vertices[] = {
         CELL_SIZE / 2,  CELL_SIZE / 2, 0.0f,   1.0f, 1.0f,
         CELL_SIZE / 2, -CELL_SIZE / 2, 0.0f,   1.0f, 0.0f,
        -CELL_SIZE / 2, -CELL_SIZE / 2, 0.0f,   0.0f, 0.0f,
        -CELL_SIZE / 2,  CELL_SIZE / 2, 0.0f,   0.0f, 1.0f
    };
    unsigned int indices[] = { 0, 1, 3, 1, 2, 3 }; // Dos triángulos para armar el cuadrado

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Atributo 0: posición de los vértices
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Atributo 1: coordenadas de textura (UV)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // cargar Texturas de Pokémon y Team Rocket
    initAllTextures();

    // Guardo las ubicaciones de las variables uniform del shader
    unsigned int projLoc = glGetUniformLocation(shaderProgram, "projection");
    unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
    unsigned int colorLoc = glGetUniformLocation(shaderProgram, "cellColor");
    unsigned int useTexLoc = glGetUniformLocation(shaderProgram, "useTexture");

    // Listas dinámicas de enemigos y proyectiles activos en pantalla
    std::vector<Enemy> enemies;
    std::vector<Projectile> projectiles;

    float timeSinceLastSpawn = 0.0f;
    float lastFrame = glfwGetTime();

    // --- BUCLE PRINCIPAL ---
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // Reiniciar partida con R al ganar o perder
        if ((currentState == GAMEOVER || currentState == VICTORY) && glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
            resetGame(enemies, projectiles, timeSinceLastSpawn);

        // Calculo deltaTime para que el movimiento no dependa de los FPS de la compu
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // --- LÓGICA DE JUEGO ---
        if (currentState == PLAYING) {
            // Spawner (se detiene al terminar de lanzar la oleada 12)
            if (!allWavesSpawned) {
                timeSinceLastSpawn += deltaTime;
                float dynamicSpawnInterval = std::max(0.65f, 2.1f - (currentWave * 0.14f)); // Salen más rápido cada oleada
                int currentWaveMaxEnemies = 8 + (currentWave * 2); // Más enemigos por ronda

                if (timeSinceLastSpawn >= dynamicSpawnInterval) {
                    int currentSides = currentWave + 2;
                    int baseHealth = 6 + (currentWave * 5) + (currentWave * currentWave); // Escalado de vida
                    float baseSpeed = 1.55f + (currentWave * 0.07f);
                    int chosenPath = enemiesSpawned % paths.size(); // Alterno entre camino 0 (arriba) y 1 (abajo)

                    // Desbloqueo enemigos más fuertes conforme avanzan las oleadas
                    int availableTypes = 4;
                    if (currentWave >= 7)      availableTypes = 8;
                    else if (currentWave >= 5) availableTypes = 7;
                    else if (currentWave >= 3) availableTypes = 6;

                    int enemyType = enemiesSpawned % availableTypes;

                    // El último enemigo de cada oleada sale como jefe (Weezing o Persian)
                    if (enemiesSpawned == currentWaveMaxEnemies - 1 && currentWave >= 2) {
                        enemyType = (currentWave >= 6) ? 7 : 6;
                    }

                    int finalHealth = baseHealth;
                    float finalSpeed = baseSpeed;

                    // Ajusto vida y velocidad según el Pokémon del Team Rocket
                    if (enemyType == 0) {        // Meowth: ágil
                        finalHealth = static_cast<int>(baseHealth * 0.85f);
                        finalSpeed = baseSpeed * 1.25f;
                    } else if (enemyType == 3) { // Zubat: muy rápido, poca vida
                        finalHealth = static_cast<int>(baseHealth * 0.65f);
                        finalSpeed = baseSpeed * 1.45f;
                    } else if (enemyType == 4) { // Wobbuffet: tanque lento
                        finalHealth = static_cast<int>(baseHealth * 1.65f);
                        finalSpeed = baseSpeed * 0.75f;
                    } else if (enemyType == 5) { // Arbok: equilibrado fuerte
                        finalHealth = static_cast<int>(baseHealth * 1.25f);
                        finalSpeed = baseSpeed * 1.05f;
                    } else if (enemyType == 6) { // Weezing: tanque pesado
                        finalHealth = static_cast<int>(baseHealth * 1.90f);
                        finalSpeed = baseSpeed * 0.70f;
                    } else if (enemyType == 7) { // Persian: jefe rápido y resistente
                        finalHealth = static_cast<int>(baseHealth * 1.75f);
                        finalSpeed = baseSpeed * 1.20f;
                    }

                    enemies.push_back({
                        paths[chosenPath][0],
                        1,
                        finalSpeed,
                        finalHealth,
                        currentSides,
                        enemyType,
                        chosenPath
                    });

                    enemiesSpawned++;
                    timeSinceLastSpawn = 0.0f;

                    // Si ya salieron todos los de esta oleada, paso a la siguiente o detengo el spawner
                    if (enemiesSpawned >= currentWaveMaxEnemies) {
                        enemiesSpawned = 0;
                        if (currentWave < MAX_WAVES) {
                            currentWave++;
                            timeSinceLastSpawn = -2.5f; // Doy 2.5s de respiro antes de la siguiente ronda
                        } else {
                            allWavesSpawned = true;
                        }
                    }
                }
            }

            // Mover Enemigos
            for (auto it = enemies.begin(); it != enemies.end(); ) {
                const auto& currentPath = paths[it->pathIndex]; // Sigo la ruta asignada a este enemigo

                if (it->currentWaypoint < currentPath.size()) {
                    glm::vec2 target = currentPath[it->currentWaypoint];
                    glm::vec2 dir = target - it->gridPos;
                    float distance = glm::length(dir);

                    if (distance > 0.0f) {
                        glm::vec2 move = glm::normalize(dir) * it->speed * deltaTime;
                        if (glm::length(move) >= distance) {
                            it->gridPos = target; // Llegó al punto de giro, pasa al siguiente
                            it->currentWaypoint++;
                        } else {
                            it->gridPos += move;
                        }
                    }
                    ++it;
                } else {
                    // Llegó a la base: resta 1 vida y desaparece
                    baseHealth--;
                    if (baseHealth <= 0) currentState = GAMEOVER;
                    it = enemies.erase(it);
                }
            }

            // 3. Disparar Torres
            for (auto& tower : towers) {
                tower.timeSinceLastFire += deltaTime;
                for (const auto& enemy : enemies) {
                    glm::vec2 enemyCenter = enemy.gridPos + glm::vec2(0.5f, 0.5f); // Apunto al centro de la celda
                    if (glm::distance(tower.gridPos, enemyCenter) <= tower.range) {
                        if (tower.timeSinceLastFire >= tower.cooldown) {
                            projectiles.push_back({tower.gridPos, enemyCenter, 22.0f, tower.damage});
                            tower.timeSinceLastFire = 0.0f;
                        }
                        break; // Solo dispara a un enemigo por turno
                    }
                }
            }

            // 4. Colisiones Proyectiles
            for (auto it = projectiles.begin(); it != projectiles.end(); ) {
                bool hit = false;
                for (auto enemyIt = enemies.begin(); enemyIt != enemies.end(); ) {
                    glm::vec2 enemyCenter = enemyIt->gridPos + glm::vec2(0.5f, 0.5f);
                    if (glm::distance(it->pos, enemyCenter) < 0.45f) { // Detecto impacto
                        enemyIt->health -= it->damage;
                        hit = true;
                        if (enemyIt->health <= 0) {
                            int bonus = (enemyIt->type >= 4) ? 3 : 0; // Oro extra si era tanque o jefe
                            playerCoins += 4 + (currentWave / 3) + bonus;
                            enemyIt = enemies.erase(enemyIt);
                        } else {
                            ++enemyIt;
                        }
                        break;
                    } else {
                        ++enemyIt;
                    }
                }

                if (hit) {
                    it = projectiles.erase(it);
                } else {
                    // Si no pegó, sigue avanzando hacia su objetivo
                    glm::vec2 dir = it->target - it->pos;
                    float distance = glm::length(dir);
                    if (distance < 0.1f) {
                        it = projectiles.erase(it); // Se borra si llegó al punto y falló
                    } else {
                        it->pos += glm::normalize(dir) * it->speed * deltaTime;
                        ++it;
                    }
                }
            }

            // 5. Condición de victoria (ya salieron las 12 oleadas y no queda ningún enemigo)
            if (allWavesSpawned && enemies.empty() && baseHealth > 0) {
                projectiles.clear();
                currentState = VICTORY;
            }
        }

        // --- RENDERIZADO ---
        int currentWidth, currentHeight;
        glfwGetFramebufferSize(window, &currentWidth, &currentHeight);
        glViewport(0, 0, currentWidth, currentHeight);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        // Cámara 2D ortográfica en píxeles (0,0 arriba a la izquierda)
        glm::mat4 projection = glm::ortho(0.0f, (float)currentWidth, (float)currentHeight, 0.0f, -1.0f, 1.0f);
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        // Calculo escala y márgenes para que el tablero quede centrado sin importar el tamaño de ventana
        float cellSize = currentHeight / (float)ROWS;
        float scaleFactor = cellSize / CELL_SIZE;
        float offsetX = (currentWidth - (COLS * cellSize)) / 2.0f;
        float offsetY = (currentHeight - (ROWS * cellSize)) / 2.0f;

        if (currentState == MENU) {
            glBindVertexArray(VAO);
            float third = currentWidth / 3.0f; // Divido la pantalla en 3 columnas para elegir inicial

            for (int i = 0; i < 3; i++) {
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3((i * third) + (third / 2.0f), currentHeight / 2.0f, 0.0f));
                model = glm::scale(model, glm::vec3(third / CELL_SIZE, currentHeight / CELL_SIZE, 1.0f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

                if (i == 0) glUniform3f(colorLoc, 0.4f, 0.8f, 0.4f); // Planta
                if (i == 1) glUniform3f(colorLoc, 0.8f, 0.4f, 0.4f); // Fuego
                if (i == 2) glUniform3f(colorLoc, 0.4f, 0.6f, 0.8f); // Agua

                glUniform1i(useTexLoc, 0);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

                // Sprite Nivel 1 en el centro
                model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3((i * third) + (third / 2.0f), currentHeight / 2.0f, 0.0f));
                model = glm::scale(model, glm::vec3(4.0f, 4.0f, 1.0f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

                glUniform1i(useTexLoc, 1);
                if (i == 0) glBindTexture(GL_TEXTURE_2D, texPlanta[0]);
                if (i == 1) glBindTexture(GL_TEXTURE_2D, texFuego[0]);
                if (i == 2) glBindTexture(GL_TEXTURE_2D, texAgua[0]);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }
        } else {
            // Mapa y Torres
            glBindVertexArray(VAO);
            for (int row = 0; row < ROWS; row++) {
                for (int col = 0; col < COLS; col++) {
                    glm::mat4 model = glm::mat4(1.0f);
                    float xPos = offsetX + (col * cellSize) + (cellSize / 2.0f);
                    float yPos = offsetY + (row * cellSize) + (cellSize / 2.0f);
                    model = glm::translate(model, glm::vec3(xPos, yPos, 0.0f));
                    model = glm::scale(model, glm::vec3(scaleFactor, scaleFactor, 1.0f));
                    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

                    // Fondo (1 = arena del camino, 0 = césped)
                    glUniform1i(useTexLoc, 0);
                    if (mapGrid[row][col] == 1) glUniform3f(colorLoc, 0.8f, 0.7f, 0.5f);
                    else glUniform3f(colorLoc, 0.2f, 0.6f, 0.2f);
                    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

                    // Torres Pokémon (valores 2, 3 y 4 representan las evoluciones 0, 1 y 2)
                    if (mapGrid[row][col] >= 2) {
                        glUniform1i(useTexLoc, 1);
                        int evoLevel = mapGrid[row][col] - 2;

                        if (selectedStarter == 1) glBindTexture(GL_TEXTURE_2D, texPlanta[evoLevel]);
                        else if (selectedStarter == 2) glBindTexture(GL_TEXTURE_2D, texFuego[evoLevel]);
                        else if (selectedStarter == 3) glBindTexture(GL_TEXTURE_2D, texAgua[evoLevel]);

                        // Agrando el sprite según su etapa evolutiva
                        float pokemonScale = 1.2f + (evoLevel * 0.2f);
                        glm::mat4 pokemonModel = glm::scale(model, glm::vec3(pokemonScale, pokemonScale, 1.0f));
                        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(pokemonModel));

                        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
                        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
                    }

                    // Contorno negro de cada celda
                    glUniform1i(useTexLoc, 0);
                    glUniform3f(colorLoc, 0.0f, 0.0f, 0.0f);
                    glDrawArrays(GL_LINE_LOOP, 0, 4);
                }
            }

            // Enemigos (Team Rocket)
            glBindVertexArray(VAO);
            glUniform1i(useTexLoc, 1);
            for (const auto& enemy : enemies) {
                glm::mat4 model = glm::mat4(1.0f);
                float enemyScale = (enemy.type >= 4) ? 1.45f : 1.2f; // Tanques y jefes se ven más grandes
                float xPos = offsetX + (enemy.gridPos.x * cellSize) + (cellSize / 2.0f);
                float yPos = offsetY + (enemy.gridPos.y * cellSize) + (cellSize / 2.0f);
                model = glm::translate(model, glm::vec3(xPos, yPos, 0.0f));
                model = glm::scale(model, glm::vec3(scaleFactor * enemyScale, scaleFactor * enemyScale, 1.0f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

                glBindTexture(GL_TEXTURE_2D, texRocket[enemy.type]);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }

            // Proyectiles (desactivo texturas para dibujarlos como cuadros amarillos)
            glBindVertexArray(VAO);
            glUniform1i(useTexLoc, 0);
            glUniform3f(colorLoc, 1.0f, 1.0f, 0.0f);
            for (const auto& proj : projectiles) {
                glm::mat4 model = glm::mat4(1.0f);
                float xPos = offsetX + (proj.pos.x * cellSize);
                float yPos = offsetY + (proj.pos.y * cellSize);
                model = glm::translate(model, glm::vec3(xPos, yPos, 0.0f));
                model = glm::scale(model, glm::vec3(scaleFactor * 0.2f, scaleFactor * 0.2f, 1.0f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }
        }

        // --- TÍTULO DE VENTANA (HUD dinámico) ---
        if (currentState == MENU) {
            glfwSetWindowTitle(window, "Tower Defense | SELECCIONA TU POKEMON (Clic Izq, Centro o Der)");
        } else if (currentState == GAMEOVER) {
            glfwSetWindowTitle(window, "GAME OVER | La base ha sido destruida (Presiona 'R' para reiniciar)");
        } else if (currentState == VICTORY) {
            glfwSetWindowTitle(window, "VICTORIA! | Derrotaste al Team Rocket en las 12 oleadas (Presiona 'R' para jugar de nuevo)");
        } else {
            std::string titleText = "Pokemon TD | Oleada: " + std::to_string(currentWave) + "/" + std::to_string(MAX_WAVES)
                                  + " | Oro: " + std::to_string(playerCoins)
                                  + " | Torre: " + std::to_string(TOWER_COST)
                                  + " | Evo2: " + std::to_string(UPGRADE_LVL2_COST)
                                  + " | Evo3: " + std::to_string(UPGRADE_LVL3_COST)
                                  + " | Vida: " + std::to_string(baseHealth);
            glfwSetWindowTitle(window, titleText.c_str());
        }

        glfwSwapBuffers(window);
    }

    // --- LIMPIEZA (libero memoria de GPU y cierro ventana) ---
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    deleteAllTextures();
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}
