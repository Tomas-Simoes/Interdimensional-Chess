#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "./managers/ChessManager.hpp"
#include "./managers/CameraManager.hpp"
#include "./managers/InputManager.hpp"
#include "./managers/RenderManager.hpp"
#include "./managers/ModelManager.hpp"

// Global pointers for GLFW callbacks
CameraManager* g_cameraManager = nullptr;
InputManager* g_inputManager = nullptr;

// Callback functions
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (g_cameraManager) {
        g_cameraManager->processMouse(xpos, ypos);
    }
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if ((action == GLFW_PRESS || action == GLFW_REPEAT) && g_inputManager) {
        g_inputManager->handleKeyPress(key);
    }
}

int main(void) {
    // Window settings
    const int WindowWidth = 1024;
    const int WindowHeight = 768;
    std::string basePath = "./";

    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WindowWidth, WindowHeight, "3D Star Trek Chess", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Initialize GLEW
    glewExperimental = true;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        glfwTerminate();
        return -1;
    }

    // OpenGL settings
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    // === INITIALIZE MANAGERS ===
    
    // Camera Manager - RESTORED to original position
    CameraManager cameraManager(
        glm::vec3(-32.0f, 15.0f, 60.0f),  // Original position
        -90.0f,                            // Original yaw
        -35.0f,                            // Original pitch (looking down at board)
        WindowWidth,
        WindowHeight
    );
    g_cameraManager = &cameraManager;

    // Game state variables
    float envRotation = 0.0f;
    float timeOfDay = 0.5f;
    bool shouldClose = false;

    // Input Manager
    InputManager inputManager(&cameraManager, &envRotation, &timeOfDay, &shouldClose);
    g_inputManager = &inputManager;

    // Set GLFW callbacks
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetKeyCallback(window, key_callback);

    // Chess Manager
    ChessManager chessManager;

    // Model Manager
    ModelManager modelManager(basePath);
    std::cout << "\nLoading models..." << std::endl;
    modelManager.loadAllModels();

    // Render Manager
    RenderManager renderManager(WindowWidth, WindowHeight, basePath);

    // Timing
    float deltaTime = 0.0f;
    float lastFrame = 0.0f;
    const float dayNightSpeed = 0.0005f;

    std::cout << "\n🎮 Jogo Iniciado!" << std::endl;
    std::cout << "👉 TAB: Escolher limite para editar" << std::endl;
    std::cout << "👉 V / B : Ajustar valor (- / +)" << std::endl;
    std::cout << "👉 C: Ligar/Desligar Restricoes" << std::endl;
    std::cout << "👉 P: Salvar (Print)" << std::endl;

    // === MAIN LOOP ===
    while (!glfwWindowShouldClose(window) && !shouldClose) {
        // Calculate delta time
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Process input
        inputManager.processMovement(window, deltaTime);

        // Create projection and view matrices
        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            (float)WindowWidth / WindowHeight,
            0.1f,
            10000.0f
        );
        glm::mat4 view = cameraManager.getViewMatrix();

        // Determine if we should show the debug box
        bool showDebugBox = cameraManager.isUsingConstraints() && (inputManager.getEditMode() > 0);

        // Render the scene
        renderManager.render(
            modelManager.getAssets(),
            chessManager,
            view,
            projection,
            cameraManager.getPosition(),
            timeOfDay,
            envRotation,
            showDebugBox,
            cameraManager.getMinX(),
            cameraManager.getMaxX(),
            cameraManager.getMinY(),
            cameraManager.getMaxY(),
            cameraManager.getMinZ(),
            cameraManager.getMaxZ()
        );

        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();

        // Update time of day
        timeOfDay += dayNightSpeed;
        if (timeOfDay > 1.0f) timeOfDay -= 1.0f;
    }

    // === CLEANUP ===
    renderManager.cleanup();
    modelManager.cleanup();

    glfwTerminate();
    return 0;
}