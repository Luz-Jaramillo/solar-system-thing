
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

// WINDOW SETTINGS

const unsigned int WIDTH = 1000;
const unsigned int HEIGHT = 1000;

const int SEGMENTS = 100;

const float PI = 3.14159265359f;

// PLANET STRUCTURE

struct Planet
{
    float orbitRadius;
    float size;
    float speed;
    float angle;

    glm::vec3 color;
};

// PLANETS

std::vector<Planet> planets =
{
    // Mercury
    {0.15f, 0.018f, 1.60f, 0.0f,
        glm::vec3(0.6f, 0.6f, 0.6f)},

    // Venus
    {0.25f, 0.027f, 1.20f, 0.0f,
        glm::vec3(0.9f, 0.6f, 0.2f)},

    // Earth
    {0.36f, 0.032f, 0.90f, 0.0f,
        glm::vec3(0.1f, 0.4f, 1.0f)},

    // Mars
    {0.47f, 0.025f, 0.70f, 0.0f,
        glm::vec3(1.0f, 0.2f, 0.1f)},

    // Jupiter
    {0.61f, 0.055f, 0.40f, 0.0f,
        glm::vec3(0.8f, 0.5f, 0.3f)},

    // Saturn
    {0.76f, 0.048f, 0.30f, 0.0f,
        glm::vec3(0.9f, 0.8f, 0.5f)},

    // Uranus
    {0.88f, 0.037f, 0.20f, 0.0f,
        glm::vec3(0.3f, 0.8f, 0.9f)},

    // Neptune
    {0.98f, 0.036f, 0.15f, 0.0f,
        glm::vec3(0.2f, 0.3f, 0.9f)}
};

// READ SHADER FILE

std::string readFile(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "Cannot open file: "
                  << path << std::endl;

        return "";
    }

    std::stringstream buffer;

    buffer << file.rdbuf();

    return buffer.str();
}

// COMPILE SHADER

unsigned int compileShader(
    unsigned int type,
    const std::string& source)
{
    unsigned int shader = glCreateShader(type);

    const char* src = source.c_str();

    glShaderSource(shader, 1, &src, nullptr);

    glCompileShader(shader);

    int success;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char info[512];

        glGetShaderInfoLog(
            shader, 512, nullptr, info
        );

        std::cerr << "Shader error:\n"
                  << info << std::endl;

        glDeleteShader(shader);

        return 0;
    }

    return shader;
}

// CREATE SHADER PROGRAM

unsigned int createShaderProgram()
{
    std::string vertexSource =
        readFile(std::string(SHADER_DIR) + "/vertex.glsl");

    std::string fragmentSource =
        readFile(std::string(SHADER_DIR) + "/fragment.glsl");

    if (vertexSource.empty() || fragmentSource.empty())
        return 0;

    unsigned int vertex = compileShader(
        GL_VERTEX_SHADER, vertexSource
    );

    unsigned int fragment = compileShader(
        GL_FRAGMENT_SHADER, fragmentSource
    );

    if (vertex == 0 || fragment == 0)
        return 0;

    unsigned int program = glCreateProgram();

    glAttachShader(program, vertex);

    glAttachShader(program, fragment);

    glLinkProgram(program);

    int success;

    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char info[512];

        glGetProgramInfoLog(
            program, 512, nullptr, info
        );

        std::cerr << "Program linking error:\n"
                  << info << std::endl;

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertex);

    glDeleteShader(fragment);

    return program;
}

// CREATE CIRCLE VERTICES

std::vector<float> createCircle()
{
    std::vector<float> vertices;

    // Center of circle
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);

    for (int i = 0; i <= SEGMENTS; i++)
    {
        float angle =
            2.0f * PI * i / SEGMENTS;

        float x = cos(angle);

        float y = sin(angle);

        vertices.push_back(x);

        vertices.push_back(y);
    }

    return vertices;
}

// DRAW CIRCLE

void drawCircle(
    unsigned int shader,
    unsigned int VAO,
    int offsetLocation,
    int scaleLocation,
    int colorLocation,
    float x,
    float y,
    float size,
    glm::vec3 color,
    bool filled)
{
    glUseProgram(shader);

    glUniform2f(
        offsetLocation, x, y
    );

    glUniform1f(
        scaleLocation, size
    );

    glUniform3f(
        colorLocation,
        color.r,
        color.g,
        color.b
    );

    glBindVertexArray(VAO);

    if (filled)
    {
        glDrawArrays(
            GL_TRIANGLE_FAN, 0, SEGMENTS + 2
        );
    }
    else
    {
        glDrawArrays(
            GL_LINE_LOOP, 1, SEGMENTS + 1
        );
    }
}



int main()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cerr << "GLFW initialization failed!"
                  << std::endl;

        return -1;
    }

    // Request OpenGL 3.3 Core
    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MAJOR, 3
    );

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MINOR, 3
    );

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    // Create window
    GLFWwindow* window = glfwCreateWindow(
        WIDTH,
        HEIGHT,
        "2D Solar System",
        nullptr,
        nullptr
    );

    if (!window)
    {
        std::cerr << "Window creation failed!"
                  << std::endl;

        glfwTerminate();

        return -1;
    }

    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);

    // Load OpenGL functions
    if (!gladLoadGLLoader(
        (GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "GLAD initialization failed!"
                  << std::endl;

        glfwDestroyWindow(window);

        glfwTerminate();

        return -1;
    }

    std::cout << "OpenGL Version: "
              << glGetString(GL_VERSION)
              << std::endl;

    // Viewport
    glViewport(0, 0, WIDTH, HEIGHT);

    // Create shaders
    unsigned int shader = createShaderProgram();

    if (shader == 0)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Create circle geometry
    std::vector<float> vertices = createCircle();

    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);

    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        2 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // Shader uniform locations
    int offsetLocation =
        glGetUniformLocation(shader, "offset");

    int scaleLocation =
        glGetUniformLocation(shader, "scale");

    int colorLocation =
        glGetUniformLocation(shader, "objectColor");

    // Time settings
    float lastFrame = 0.0f;

    float simulationSpeed = 1.0f;

    bool paused = false;

    bool previousSpace = false;

    // RENDER LOOP
  
    while (!glfwWindowShouldClose(window))
    {
        // Calculate time
        float currentFrame = glfwGetTime();

        float deltaTime = currentFrame - lastFrame;

        lastFrame = currentFrame;

        // Keyboard controls
        if (glfwGetKey(window, GLFW_KEY_ESCAPE)
            == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        bool currentSpace =
            glfwGetKey(window, GLFW_KEY_SPACE)
            == GLFW_PRESS;

        if (currentSpace && !previousSpace)
        {
            paused = !paused;
        }

        previousSpace = currentSpace;

        if (glfwGetKey(window, GLFW_KEY_EQUAL)
            == GLFW_PRESS)
        {
            simulationSpeed += 0.5f * deltaTime;
        }

        if (glfwGetKey(window, GLFW_KEY_MINUS)
            == GLFW_PRESS)
        {
            simulationSpeed -= 0.5f * deltaTime;
        }

        if (simulationSpeed < 0.1f)
            simulationSpeed = 0.1f;

        if (simulationSpeed > 10.0f)
            simulationSpeed = 10.0f;

        // Clear screen
        glClearColor(
            0.015f, 0.015f, 0.045f, 1.0f
        );

        glClear(GL_COLOR_BUFFER_BIT);

        // Draw orbital paths
        for (const Planet& planet : planets)
        {
            drawCircle(
                shader,
                VAO,
                offsetLocation,
                scaleLocation,
                colorLocation,
                0.0f,
                0.0f,
                planet.orbitRadius,
                glm::vec3(0.18f, 0.20f, 0.30f),
                false
            );
        }

        // Draw Sun
        drawCircle(
            shader,
            VAO,
            offsetLocation,
            scaleLocation,
            colorLocation,
            0.0f,
            0.0f,
            0.09f,
            glm::vec3(1.0f, 0.65f, 0.05f),
            true
        );

        // Update and draw planets
        for (Planet& planet : planets)
        {
            if (!paused)
            {
                planet.angle +=
                    planet.speed *
                    deltaTime *
                    simulationSpeed;
            }

            float x =
                planet.orbitRadius *
                cos(planet.angle);

            float y =
                planet.orbitRadius *
                sin(planet.angle);

            drawCircle(
                shader,
                VAO,
                offsetLocation,
                scaleLocation,
                colorLocation,
                x,
                y,
                planet.size,
                planet.color,
                true
            );
        }

        // Display frame
        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    // Clean up GPU resources
    glDeleteVertexArrays(1, &VAO);

    glDeleteBuffers(1, &VBO);

    glDeleteProgram(shader);

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}
