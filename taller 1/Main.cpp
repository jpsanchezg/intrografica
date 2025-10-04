#include <iostream>
using namespace std;

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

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
    // Verde chillón / neón
    FragColor = vec4(0.0, 1.0, 0.2, 1.0);
}
)";

// Vertex data for the original triangle with multiple faces
float triangleVertices[] = {
    -0.1f,  0.1f + 0.5f, 0.0f,
     0.1f,  0.1f + 0.5f, 0.0f,
    -0.1f, -0.1f + 0.5f, 0.0f,

     0.1f,  0.1f + 0.5f, 0.0f,
     0.1f, -0.1f + 0.5f, 0.0f,
    -0.1f, -0.1f + 0.5f, 0.0f,

    -0.1f - 0.5f,  0.1f - 0.5f, 0.0f,
     0.1f - 0.5f,  0.1f - 0.5f, 0.0f,
    -0.1f - 0.5f, -0.1f - 0.5f, 0.0f,

     0.1f - 0.5f,  0.1f - 0.5f, 0.0f,
     0.1f - 0.5f, -0.1f - 0.5f, 0.0f,
    -0.1f - 0.5f, -0.1f - 0.5f, 0.0f,

    -0.1f + 0.5f,  0.1f - 0.5f, 0.0f,
     0.1f + 0.5f,  0.1f - 0.5f, 0.0f,
    -0.1f + 0.5f, -0.1f - 0.5f, 0.0f,

     0.1f + 0.5f,  0.1f - 0.5f, 0.0f,
     0.1f + 0.5f, -0.1f - 0.5f, 0.0f,
    -0.1f + 0.5f, -0.1f - 0.5f, 0.0f
};

float gridVertices[] = {
    // Grid lines (simple 10x10 grid centered at origin)
    -5.0f, 0.0f, -5.0f,  5.0f, 0.0f, -5.0f,
     5.0f, 0.0f, -5.0f,  5.0f, 0.0f,  5.0f,
     5.0f, 0.0f,  5.0f, -5.0f, 0.0f,  5.0f,
    -5.0f, 0.0f,  5.0f, -5.0f, 0.0f, -5.0f,
    // Additional lines for a fuller grid (every 1 unit)
    -5.0f, 0.0f, -4.0f,  5.0f, 0.0f, -4.0f,
    -5.0f, 0.0f, -3.0f,  5.0f, 0.0f, -3.0f,
    -5.0f, 0.0f, -2.0f,  5.0f, 0.0f, -2.0f,
    -5.0f, 0.0f, -1.0f,  5.0f, 0.0f, -1.0f,
     5.0f, 0.0f,  1.0f, -5.0f, 0.0f,  1.0f,
     5.0f, 0.0f,  2.0f, -5.0f, 0.0f,  2.0f,
     5.0f, 0.0f,  3.0f, -5.0f, 0.0f,  3.0f,
     5.0f, 0.0f,  4.0f, -5.0f, 0.0f,  4.0f
};

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "parcial1.com", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGL()) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    glViewport(0, 0, 800, 800);

    // Vertex Shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Fragment Shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Shader Program
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // VAO and VBO for Triangle
    GLuint triangleVAO, triangleVBO;
    glGenVertexArrays(1, &triangleVAO);
    glGenBuffers(1, &triangleVBO);

    glBindVertexArray(triangleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangleVertices), triangleVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // VAO and VBO for Grid
    GLuint gridVAO, gridVBO;
    glGenVertexArrays(1, &gridVAO);
    glGenBuffers(1, &gridVBO);

    glBindVertexArray(gridVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gridVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(gridVertices), gridVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Dark background for better contrast

    // Uniform locations
    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
    GLint projectionLoc = glGetUniformLocation(shaderProgram, "projection");
    if (modelLoc == -1 || viewLoc == -1 || projectionLoc == -1) {
        std::cout << "Uniform location not found!" << std::endl;
    }

    // Camera and projection setup
    glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f); // Start further back
    glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 view = glm::lookAt(cameraPos, cameraTarget, cameraUp);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);

    float cameraSpeed = 0.05f; // Base speed
    bool fastMode = false;

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Model matrix for triangle
        glm::mat4 model = glm::mat4(1.0f);
        float angle = static_cast<float>(glfwGetTime()) * glm::radians(45.0f); // Slower rotation
        model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f)); // Fixed offset
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        // Camera movement
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
            fastMode = true;
        }
        else {
            fastMode = false;
        }
        float currentSpeed = fastMode ? cameraSpeed * 2.0f : cameraSpeed;

        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            cameraPos.x -= currentSpeed;
            std::cout << "Camera Pos: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")\n";
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            cameraPos.x += currentSpeed;
            std::cout << "Camera Pos: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")\n";
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            cameraPos.y += currentSpeed;
            std::cout << "Camera Pos: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")\n";
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            cameraPos.y -= currentSpeed;
            std::cout << "Camera Pos: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")\n";
        }
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            cameraPos.z -= currentSpeed;
            std::cout << "Camera Pos: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")\n";
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            cameraPos.z += currentSpeed;
            std::cout << "Camera Pos: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")\n";
        }

        // Update view matrix
        view = glm::lookAt(cameraPos, cameraTarget, cameraUp);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        // Draw Triangle
        glBindVertexArray(triangleVAO);
        glDrawArrays(GL_TRIANGLES, 0, 18); // 6 triangles (18 vertices)

        // Draw Grid (white lines)
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0f))); // Identity for grid
        glBindVertexArray(gridVAO);
        glDrawArrays(GL_LINES, 0, 24); // 12 lines (24 vertices)

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &triangleVAO);
    glDeleteBuffers(1, &triangleVBO);
    glDeleteVertexArrays(1, &gridVAO);
    glDeleteBuffers(1, &gridVBO);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}