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
uniform mat4 transform;
void main()
{
    gl_Position = transform * vec4(aPos, 1.0);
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

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "This parcial.com", NULL, NULL);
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

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // Verificación de compilación del vertex shader
    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Verificación de compilación del fragment shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Verificación de enlace del programa
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    float size = 0.1f;
    GLfloat vertices[] = {
        -size,  size + 0.5f, 0.0f,
         size,  size + 0.5f, 0.0f,
        -size, -size + 0.5f, 0.0f,

         size,  size + 0.5f, 0.0f,
         size, -size + 0.5f, 0.0f,
        -size, -size + 0.5f, 0.0f,

        -size - 0.5f,  size - 0.5f, 0.0f,
         size - 0.5f,  size - 0.5f, 0.0f,
        -size - 0.5f, -size - 0.5f, 0.0f,

         size - 0.5f,  size - 0.5f, 0.0f,
         size - 0.5f, -size - 0.5f, 0.0f,
        -size - 0.5f, -size - 0.5f, 0.0f,

        -size + 0.5f,  size - 0.5f, 0.0f,
         size + 0.5f,  size - 0.5f, 0.0f,
        -size + 0.5f, -size - 0.5f, 0.0f,

         size + 0.5f,  size - 0.5f, 0.0f,
         size + 0.5f, -size - 0.5f, 0.0f,
        -size + 0.5f, -size - 0.5f, 0.0f,
    };

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    GLint transformLoc = glGetUniformLocation(shaderProgram, "transform");

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Calcular la matriz de transformación
        glm::mat4 transform = glm::mat4(1.0f); // Identity matrix

        // Rotación (90 grados por segundo)
        float angle = static_cast<float>(glfwGetTime()) * glm::radians(90.0f); // 90 grados por segundo
        transform = glm::rotate(transform, angle, glm::vec3(0.0f, 0.0f, 1.0f));

        // Traslación (mover hacia la derecha y arriba un poco)
        transform = glm::translate(transform, glm::vec3(0.2f, 0.2f, 0.0f));

        // Sesgado (shear en X basado en Y)
        glm::mat4 shear = glm::mat4(1.0f);
        shear[0][1] = 0.5f * cos(static_cast<float>(glfwGetTime())); // Sesgado dinámico
        transform = shear * transform;

        // Enviar la matriz al shader
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

        glBindVertexArray(VAO);

        glDrawArrays(GL_TRIANGLES, 0, 18);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Liberar memoria
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}