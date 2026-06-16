#include <iostream>
#include <vector>
#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Camera.h"

const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 0.0f, 5.0f));

float lastX = WIDTH / 2.0f;
float lastY = HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Lista que guarda os pontos da trajetória
std::vector<glm::vec3> trajectoryPoints;

// Posição atual da esfera
glm::vec3 objectPosition(0.0f, 0.0f, 0.0f);

// Índice do ponto que a esfera está seguindo
int currentTargetIndex = 0;

// Velocidade da esfera
float objectSpeed = 1.5f;

// Pausar ou continuar movimento
bool animationEnabled = true;

const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

void main()
{
    // Esfera vermelha
    FragColor = vec4(1.0, 0.0, 0.0, 1.0);
}
)";

void showControls()
{
    std::cout << "==============================" << std::endl;
    std::cout << " ESFERA COM TRAJETORIA" << std::endl;
    std::cout << "==============================" << std::endl;
    std::cout << "W      - mover para frente" << std::endl;
    std::cout << "S      - mover para tras" << std::endl;
    std::cout << "A      - mover para esquerda" << std::endl;
    std::cout << "D      - mover para direita" << std::endl;
    std::cout << "Mouse  - mudar direcao da camera" << std::endl;
    std::cout << "Scroll - zoom in / zoom out" << std::endl;
    std::cout << "P      - adicionar ponto de trajetoria" << std::endl;
    std::cout << "SPACE  - pausar / continuar movimento" << std::endl;
    std::cout << "C      - limpar trajetoria" << std::endl;
    std::cout << "ESC    - fechar aplicacao" << std::endl;
    std::cout << "==============================" << std::endl;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = static_cast<float>(xpos);
        lastY = static_cast<float>(ypos);
        firstMouse = false;
    }

    float xoffset = static_cast<float>(xpos) - lastX;
    float yoffset = lastY - static_cast<float>(ypos);

    lastX = static_cast<float>(xpos);
    lastY = static_cast<float>(ypos);

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void addTrajectoryPoint()
{
    // Cria um ponto 3 unidades na frente da câmera
    glm::vec3 newPoint = camera.Position + camera.Front * 3.0f;

    // Guarda esse ponto na lista
    trajectoryPoints.push_back(newPoint);

    std::cout << "Ponto adicionado: "
              << newPoint.x << ", "
              << newPoint.y << ", "
              << newPoint.z << std::endl;

    // Se for o primeiro ponto, coloca a esfera nele
    if (trajectoryPoints.size() == 1)
    {
        objectPosition = newPoint;
        currentTargetIndex = 0;
    }
}

void updateObjectTrajectory(float deltaTime)
{
    if (!animationEnabled)
        return;

    // Com menos de 2 pontos, não tem caminho para seguir
    if (trajectoryPoints.size() < 2)
        return;

    glm::vec3 target = trajectoryPoints[currentTargetIndex];

    glm::vec3 direction = target - objectPosition;
    float distance = glm::length(direction);

    // Se chegou perto do ponto, passa para o próximo
    if (distance < 0.05f)
    {
        currentTargetIndex++;

        // Quando chega no último ponto, volta para o primeiro
        if (currentTargetIndex >= trajectoryPoints.size())
            currentTargetIndex = 0;

        return;
    }

    direction = glm::normalize(direction);

    // Move a esfera na direção do ponto
    objectPosition += direction * objectSpeed * deltaTime;
}

void processInput(GLFWwindow* window)
{
    static bool pPressed = false;
    static bool spacePressed = false;
    static bool cPressed = false;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);

    // Adiciona ponto com P
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS && !pPressed)
    {
        addTrajectoryPoint();
        pPressed = true;
    }

    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_RELEASE)
    {
        pPressed = false;
    }

    // Pausa ou continua com SPACE
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !spacePressed)
    {
        animationEnabled = !animationEnabled;

        if (animationEnabled)
            std::cout << "Movimento ativado." << std::endl;
        else
            std::cout << "Movimento pausado." << std::endl;

        spacePressed = true;
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
    {
        spacePressed = false;
    }

    // Limpa os pontos com C
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS && !cPressed)
    {
        trajectoryPoints.clear();
        objectPosition = glm::vec3(0.0f, 0.0f, 0.0f);
        currentTargetIndex = 0;

        std::cout << "Trajetoria limpa." << std::endl;

        cPressed = true;
    }

    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_RELEASE)
    {
        cPressed = false;
    }
}

unsigned int compileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "Erro ao compilar shader:\n" << infoLog << std::endl;
    }

    return shader;
}

unsigned int createShaderProgram()
{
    unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    int success;
    char infoLog[512];

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "Erro ao linkar shader program:\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

// Cria os vértices e índices de uma esfera
void createSphere(
    std::vector<float>& vertices,
    std::vector<unsigned int>& indices,
    float radius,
    int sectorCount,
    int stackCount
)
{
    const float PI = 3.14159265359f;

    for (int i = 0; i <= stackCount; i++)
    {
        float stackAngle = PI / 2 - i * PI / stackCount;

        float xy = radius * cos(stackAngle);
        float z = radius * sin(stackAngle);

        for (int j = 0; j <= sectorCount; j++)
        {
            float sectorAngle = j * 2 * PI / sectorCount;

            float x = xy * cos(sectorAngle);
            float y = xy * sin(sectorAngle);

            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
        }
    }

    for (int i = 0; i < stackCount; i++)
    {
        int k1 = i * (sectorCount + 1);
        int k2 = k1 + sectorCount + 1;

        for (int j = 0; j < sectorCount; j++, k1++, k2++)
        {
            if (i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if (i != stackCount - 1)
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }
}

int main()
{
    showControls();

    if (!glfwInit())
    {
        std::cout << "Erro ao inicializar GLFW." << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Esfera com Trajetoria", NULL, NULL);

    if (window == NULL)
    {
        std::cout << "Erro ao criar janela GLFW." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Erro ao inicializar GLAD." << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    unsigned int shaderProgram = createShaderProgram();

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    // Cria uma esfera de raio 0.5
    createSphere(vertices, indices, 0.5f, 36, 18);

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        // Atualiza a posição da esfera seguindo a trajetória
        updateObjectTrajectory(deltaTime);

        // Fundo branco
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glm::mat4 model = glm::mat4(1.0f);

        // Move a esfera para a posição atual
        model = glm::translate(model, objectPosition);

        glm::mat4 view = camera.GetViewMatrix();

        glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            static_cast<float>(WIDTH) / static_cast<float>(HEIGHT),
            0.1f,
            100.0f
        );

        int modelLoc = glGetUniformLocation(shaderProgram, "model");
        int viewLoc = glGetUniformLocation(shaderProgram, "view");
        int projectionLoc = glGetUniformLocation(shaderProgram, "projection");

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(VAO);

        // Desenha a esfera
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();

    return 0;
}