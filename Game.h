#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Shader.h"

struct Ghost {
    glm::vec3 pos;
    glm::vec3 target;
    float speed;
};

class Game {
public:
    Game();
    void Update(float deltaTime, int keyW, int keyA, int keyS, int keyD);
    void Draw(Shader& shader, unsigned int cubeVAO, unsigned int sphereVAO);
    glm::vec3 GetPlayerPos();
    int GetScore() { return score; }
    bool IsGameWon() { return gameWon; }

private:
    glm::vec3 playerPos;
    glm::vec3 playerDir;
    glm::vec3 nextDir;
    float playerSpeed;
    std::vector<Ghost> ghosts;
    std::vector<glm::vec3> pellets;
    int maze[15][15];
    int score;
    bool gameWon;

    void InitMaze();
    void DrawMaze(Shader& shader, unsigned int cubeVAO);
    bool CheckCollision(int x, int z);
    void ResetGame();
    void MovePlayer(float deltaTime, int keyW, int keyA, int keyS, int keyD);
    void MoveGhost(Ghost& ghost, float deltaTime, int ghostIndex);
};