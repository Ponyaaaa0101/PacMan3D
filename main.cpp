#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <string>
#include "Camera.h"
#include "Game.h"
#include "Shader.h"

const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
out vec3 FragPos;
out vec3 Normal;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main() {
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
in vec3 FragPos;
in vec3 Normal;
uniform vec3 objectColor;
uniform vec3 lightPos;
void main() {
    float ambient = 0.5;
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 result = (ambient + diff) * objectColor;
    FragColor = vec4(result, 1.0);
}
)";

int main() {
    system("chcp 65001 > nul");
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1024, 768, "CourseWork: PacMan 3D", NULL, NULL);
    if (window == NULL) {
        std::cout << "Ошибка создания окна GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Ошибка инициализации GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    float cubeVertices[] = {
        -0.5f,-0.5f,-0.5f,  0,0,-1,  0.5f,-0.5f,-0.5f,  0,0,-1,  0.5f, 0.5f,-0.5f,  0,0,-1,
         0.5f, 0.5f,-0.5f,  0,0,-1, -0.5f, 0.5f,-0.5f,  0,0,-1, -0.5f,-0.5f,-0.5f,  0,0,-1,
        -0.5f,-0.5f, 0.5f,  0,0, 1,  0.5f,-0.5f, 0.5f,  0,0, 1,  0.5f, 0.5f, 0.5f,  0,0, 1,
         0.5f, 0.5f, 0.5f,  0,0, 1, -0.5f, 0.5f, 0.5f,  0,0, 1, -0.5f,-0.5f, 0.5f,  0,0, 1,
        -0.5f, 0.5f, 0.5f, -1,0,0, -0.5f, 0.5f,-0.5f, -1,0,0, -0.5f,-0.5f,-0.5f, -1,0,0,
        -0.5f,-0.5f,-0.5f, -1,0,0, -0.5f,-0.5f, 0.5f, -1,0,0, -0.5f, 0.5f, 0.5f, -1,0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  0.5f, 0.5f,-0.5f,  1,0,0,  0.5f,-0.5f,-0.5f,  1,0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,  0.5f,-0.5f, 0.5f,  1,0,0,  0.5f, 0.5f, 0.5f,  1,0,0,
        -0.5f,-0.5f,-0.5f,  0,-1,0,  0.5f,-0.5f,-0.5f,  0,-1,0,  0.5f,-0.5f, 0.5f,  0,-1,0,
         0.5f,-0.5f, 0.5f,  0,-1,0, -0.5f,-0.5f, 0.5f,  0,-1,0, -0.5f,-0.5f,-0.5f,  0,-1,0,
        -0.5f, 0.5f,-0.5f,  0,1,0,  0.5f, 0.5f,-0.5f,  0,1,0,  0.5f, 0.5f, 0.5f,  0,1,0,
         0.5f, 0.5f, 0.5f,  0,1,0, -0.5f, 0.5f, 0.5f,  0,1,0, -0.5f, 0.5f,-0.5f,  0,1,0
    };

    unsigned int cubeVBO, cubeVAO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    Shader shader(vertexShaderSource, fragmentShaderSource);
    ThirdPersonCamera camera(glm::vec3(0.0f));
    Game game;

    std::string title = "CourseWork: PacMan 3D | Счет: 0";
    glfwSetWindowTitle(window, title.c_str());

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        static float lastFrame = 0.0f;
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        int keyW = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
        int keyS = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
        int keyA = glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS;
        int keyD = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS;

        game.Update(deltaTime, keyW, keyA, keyS, keyD);

        // Обновляем заголовок окна
        static int lastScore = -1;
        if (game.GetScore() != lastScore) {
            lastScore = game.GetScore();
            if (game.IsGameWon()) {
                glfwSetWindowTitle(window, "ВЫ ВЫИГРАЛИ! Нажмите ESC для выхода.");
            }
            else {
                title = "CourseWork: PacMan 3D | Счет: " + std::to_string(game.GetScore());
                glfwSetWindowTitle(window, title.c_str());
            }
        }

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix(game.GetPlayerPos());

        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("lightPos", glm::vec3(5.0f, 15.0f, 5.0f));

        game.Draw(shader, cubeVAO, cubeVAO);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}