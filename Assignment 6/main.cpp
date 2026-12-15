#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Vertex shader: scale first, then translate (offset)
const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform vec2 scale;\n"
    "uniform vec2 offset;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x * scale.x + offset.x, aPos.y * scale.y + offset.y, aPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 shapeColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = shapeColor;\n"
    "}\0";

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // The assignment does not mention a title, so the student ID is used as in Assignment 5
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "0432410005101049", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int colorLocation  = glGetUniformLocation(shaderProgram, "shapeColor");
    int scaleLocation  = glGetUniformLocation(shaderProgram, "scale");
    int offsetLocation = glGetUniformLocation(shaderProgram, "offset");

    // Rectangle (not a square) centered at the origin: 2 triangles = 6 vertices
    float vertices[] = {
        -0.25f,  0.15f, 0.0f,   // top-left
        -0.25f, -0.15f, 0.0f,   // bottom-left
         0.25f, -0.15f, 0.0f,   // bottom-right

        -0.25f,  0.15f, 0.0f,   // top-left
         0.25f, -0.15f, 0.0f,   // bottom-right
         0.25f,  0.15f, 0.0f    // top-right
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);   // black background
        glClear(GL_COLOR_BUFFER_BIT);

        float time = (float)glfwGetTime();

        // t moves between 0 and 1: red (t = 0) to white (t = 1)
        float t = sin(time) * 0.5f + 0.5f;

        // magnify along x while squeezing along y, then the opposite
        float sx = 1.0f + 0.4f * sin(2.0f * time);
        float sy = 1.0f - 0.4f * sin(2.0f * time);

        // translation in the x and y directions
        float tx = 0.5f * sin(time);
        float ty = 0.4f * cos(0.7f * time);

        glUseProgram(shaderProgram);
        glUniform4f(colorLocation, 1.0f, t, t, 1.0f);   // (1, t, t): red to white
        glUniform2f(scaleLocation, sx, sy);
        glUniform2f(offsetLocation, tx, ty);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
