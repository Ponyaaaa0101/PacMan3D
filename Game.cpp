#include "Game.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <cstdlib>

Game::Game() {
    playerSpeed = 4.0f;
    InitMaze();
    ResetGame();
}

void Game::InitMaze() {
    for (int y = 0; y < 15; y++) {
        for (int x = 0; x < 15; x++) {
            if (x == 0 || y == 0 || x == 14 || y == 14) maze[y][x] = 1;
            else if (x % 2 == 0 && y % 2 == 0 && x < 13 && y < 13) maze[y][x] = 1;
            else maze[y][x] = 0;
        }
    }
}

void Game::ResetGame() {
    playerPos = glm::vec3(1.0f, 0.5f, 1.0f);
    playerDir = glm::vec3(1.0f, 0.0f, 0.0f);
    nextDir = playerDir;
    score = 0;
    gameWon = false;

    ghosts.clear();

    // 5 ВРАГОВ (увеличенная скорость и разнесенные стартовые позиции)
    // 0: Красный (центр)
    ghosts.push_back({ glm::vec3(7.0f, 0.5f, 7.0f), glm::vec3(7.0f, 0.5f, 1.0f), 3.0f });
    // 1: Розовый (правый верх)
    ghosts.push_back({ glm::vec3(13.0f, 0.5f, 13.0f), glm::vec3(13.0f, 0.5f, 9.0f), 2.5f });
    // 2: Голубой (правый низ)
    ghosts.push_back({ glm::vec3(13.0f, 0.5f, 1.0f), glm::vec3(9.0f, 0.5f, 1.0f), 2.5f });
    // 3: Оранжевый (левый верх)
    ghosts.push_back({ glm::vec3(1.0f, 0.5f, 13.0f), glm::vec3(1.0f, 0.5f, 9.0f), 2.2f });
    // 4: Фиолетовый (левый низ, на (1,9), чтобы не убивать на старте)
    ghosts.push_back({ glm::vec3(1.0f, 0.5f, 9.0f), glm::vec3(5.0f, 0.5f, 9.0f), 2.2f });

    pellets.clear();
    for (int y = 1; y < 14; y++) {
        for (int x = 1; x < 14; x++) {
            if (maze[y][x] == 0 && !(x == 1 && y == 1)) {
                pellets.push_back(glm::vec3((float)x, 0.5f, (float)y));
            }
        }
    }
}

bool Game::CheckCollision(int x, int z) {
    if (x < 0 || x >= 15 || z < 0 || z >= 15) return true;
    return maze[z][x] == 1;
}

// ТВОЕ ИДЕАЛЬНОЕ ПЕРЕДВИЖЕНИЕ ИГРОКА
void Game::MovePlayer(float deltaTime, int keyW, int keyA, int keyS, int keyD) {
    if (keyW) nextDir = glm::vec3(0.0f, 0.0f, -1.0f);
    if (keyS) nextDir = glm::vec3(0.0f, 0.0f, 1.0f);
    if (keyA) nextDir = glm::vec3(-1.0f, 0.0f, 0.0f);
    if (keyD) nextDir = glm::vec3(1.0f, 0.0f, 0.0f);

    float targetX = round(playerPos.x);
    float targetZ = round(playerPos.z);
    glm::vec3 center(targetX, 0.5f, targetZ);

    if (glm::distance(playerPos, center) < 0.1f) {
        int nextX = (int)round(playerPos.x + nextDir.x);
        int nextZ = (int)round(playerPos.z + nextDir.z);
        if (!CheckCollision(nextX, nextZ)) {
            playerDir = nextDir;
        }
    }

    glm::vec3 nextPos = playerPos + playerDir * playerSpeed * deltaTime;
    int nextGridX = (int)round(nextPos.x);
    int nextGridZ = (int)round(nextPos.z);

    if (!CheckCollision(nextGridX, nextGridZ)) {
        playerPos = nextPos;
    }
    else {
        playerPos = center;
    }
}

// ВРАГИ С ЖЕСТКИМ ПАТРУЛЕМ (5 штук)
void Game::MoveGhost(Ghost& ghost, float deltaTime, int ghostIndex) {
    glm::vec3 dirToTarget = ghost.target - ghost.pos;

    if (glm::length(dirToTarget) > 0.05f) {
        glm::vec3 move = glm::normalize(dirToTarget) * ghost.speed * deltaTime;
        if (glm::length(move) > glm::length(dirToTarget)) move = dirToTarget;
        ghost.pos += move;
        return;
    }

    // МАРШРУТЫ ДЛЯ 5 ВРАГОВ
    if (ghostIndex == 0) {
        // КРАСНЫЙ (центр)
        if (ghost.target.x == 7.0f && ghost.target.z == 1.0f) ghost.target = glm::vec3(7.0f, 0.5f, 13.0f);
        else ghost.target = glm::vec3(7.0f, 0.5f, 1.0f);
    }
    else if (ghostIndex == 1) {
        // РОЗОВЫЙ (правый верх)
        if (ghost.target.x == 13.0f && ghost.target.z == 9.0f) ghost.target = glm::vec3(9.0f, 0.5f, 9.0f);
        else if (ghost.target.x == 9.0f && ghost.target.z == 9.0f) ghost.target = glm::vec3(9.0f, 0.5f, 13.0f);
        else if (ghost.target.x == 9.0f && ghost.target.z == 13.0f) ghost.target = glm::vec3(13.0f, 0.5f, 13.0f);
        else ghost.target = glm::vec3(13.0f, 0.5f, 9.0f);
    }
    else if (ghostIndex == 2) {
        // ГОЛУБОЙ (правый низ)
        if (ghost.target.x == 9.0f && ghost.target.z == 1.0f) ghost.target = glm::vec3(9.0f, 0.5f, 5.0f);
        else if (ghost.target.x == 9.0f && ghost.target.z == 5.0f) ghost.target = glm::vec3(13.0f, 0.5f, 5.0f);
        else if (ghost.target.x == 13.0f && ghost.target.z == 5.0f) ghost.target = glm::vec3(13.0f, 0.5f, 1.0f);
        else ghost.target = glm::vec3(9.0f, 0.5f, 1.0f);
    }
    else if (ghostIndex == 3) {
        // ОРАНЖЕВЫЙ (левый верх)
        if (ghost.target.x == 1.0f && ghost.target.z == 9.0f) ghost.target = glm::vec3(5.0f, 0.5f, 9.0f);
        else if (ghost.target.x == 5.0f && ghost.target.z == 9.0f) ghost.target = glm::vec3(5.0f, 0.5f, 13.0f);
        else if (ghost.target.x == 5.0f && ghost.target.z == 13.0f) ghost.target = glm::vec3(1.0f, 0.5f, 13.0f);
        else ghost.target = glm::vec3(1.0f, 0.5f, 9.0f);
    }
    else if (ghostIndex == 4) {
        // ФИОЛЕТОВЫЙ (левый низ)
        if (ghost.target.x == 5.0f && ghost.target.z == 9.0f) ghost.target = glm::vec3(5.0f, 0.5f, 5.0f);
        else if (ghost.target.x == 5.0f && ghost.target.z == 5.0f) ghost.target = glm::vec3(1.0f, 0.5f, 5.0f);
        else if (ghost.target.x == 1.0f && ghost.target.z == 5.0f) ghost.target = glm::vec3(1.0f, 0.5f, 9.0f);
        else ghost.target = glm::vec3(5.0f, 0.5f, 9.0f);
    }
}

void Game::Update(float deltaTime, int keyW, int keyA, int keyS, int keyD) {
    if (gameWon) return;

    MovePlayer(deltaTime, keyW, keyA, keyS, keyD);

    for (auto it = pellets.begin(); it != pellets.end(); ) {
        if (glm::distance(playerPos, *it) < 0.6f) {
            it = pellets.erase(it);
            score += 1;
            std::cout << "Счет: " << score << std::endl;
        }
        else {
            ++it;
        }
    }

    if (pellets.empty()) {
        gameWon = true;
        std::cout << "ВЫ ВЫИГРАЛИ!" << std::endl;
        return;
    }

    for (int i = 0; i < ghosts.size(); i++) {
        if (glm::distance(playerPos, ghosts[i].pos) < 0.7f) {
            std::cout << "Вас поймали! Респавн. Счет: " << score << std::endl;
            ResetGame();
            return;
        }
        MoveGhost(ghosts[i], deltaTime, i);
    }
}

void Game::Draw(Shader& shader, unsigned int cubeVAO, unsigned int sphereVAO) {
    DrawMaze(shader, cubeVAO);

    // ИГРОК
    shader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 0.0f));
    glm::mat4 model = glm::translate(glm::mat4(1.0f), playerPos) * glm::scale(glm::mat4(1.0f), glm::vec3(0.8f));
    shader.setMat4("model", model);
    glBindVertexArray(sphereVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // ВРАГИ
    for (int i = 0; i < ghosts.size(); i++) {
        if (i == 0) shader.setVec3("objectColor", glm::vec3(1.0f, 0.0f, 0.0f)); // Красный
        if (i == 1) shader.setVec3("objectColor", glm::vec3(1.0f, 0.7f, 0.7f)); // Розовый
        if (i == 2) shader.setVec3("objectColor", glm::vec3(0.0f, 0.8f, 1.0f)); // Голубой
        if (i == 3) shader.setVec3("objectColor", glm::vec3(1.0f, 0.5f, 0.0f)); // Оранжевый
        if (i == 4) shader.setVec3("objectColor", glm::vec3(0.6f, 0.0f, 1.0f)); // Фиолетовый

        model = glm::translate(glm::mat4(1.0f), ghosts[i].pos) * glm::scale(glm::mat4(1.0f), glm::vec3(0.8f));
        shader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    // ТОЧКИ
    shader.setVec3("objectColor", glm::vec3(1.0f, 0.8f, 0.8f));
    for (auto& p : pellets) {
        model = glm::translate(glm::mat4(1.0f), p) * glm::scale(glm::mat4(1.0f), glm::vec3(0.2f));
        shader.setMat4("model", model);
        glBindVertexArray(sphereVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
}

void Game::DrawMaze(Shader& shader, unsigned int cubeVAO) {
    shader.setVec3("objectColor", glm::vec3(0.1f, 0.2f, 0.8f));
    glBindVertexArray(cubeVAO);
    for (int y = 0; y < 15; y++) {
        for (int x = 0; x < 15; x++) {
            if (maze[y][x] == 1) {
                glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3((float)x, 1.0f, (float)y));
                shader.setMat4("model", model);
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
        }
    }
}

glm::vec3 Game::GetPlayerPos() { return playerPos; }