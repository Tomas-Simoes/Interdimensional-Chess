#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include "CameraManager.hpp"

class InputManager {
private:
    CameraManager* camera;
    float* envRotation;
    float* timeOfDay;
    bool* shouldClose;
    
    int editMode;
    const std::string modeNames[12] = {
        "NENHUM (Apenas Jogar)", 
        "YAW MIN (Limite Olhar Esq)", "YAW MAX (Limite Olhar Dir)",
        "MIN X (Parede Esquerda)", "MAX X (Parede Direita)",
        "MIN Z (Parede Fundo)", "MAX Z (Parede Frente/Vazio)",
        "MIN Y (Chao)", "MAX Y (Teto)",
        "ROTACAO AMBIENTE (Giro Y)",
        "PITCH MIN (Olhar p/ Baixo)", "PITCH MAX (Olhar p/ Cima)" 
    };

public:
    InputManager(CameraManager* cam, float* envRot, float* tod, bool* close)
        : camera(cam), envRotation(envRot), timeOfDay(tod), shouldClose(close), editMode(0) {}

    void processMovement(GLFWwindow* window, float deltaTime) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            *shouldClose = true;
        }

        float speed = 25.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
            speed *= 2.0f;
        }

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera->moveForward(speed);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera->moveBackward(speed);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera->moveLeft(speed);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera->moveRight(speed);
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) camera->moveUp(speed);
        if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) camera->moveDown(speed);
    }

    void handleKeyPress(int key) {
        if (key == GLFW_KEY_TAB) {
            editMode++;
            if (editMode > 11) editMode = 0;
            std::cout << "\n>> MODO EDICAO: " << modeNames[editMode] << std::endl;
            if (editMode == 0) {
                std::cout << "(Caixa Vermelha meramente ilustrativa)" << std::endl;
            } else {
                std::cout << "(Aperte V/B para mover a " << modeNames[editMode] << ")" << std::endl;
            }
        }

        if (key == GLFW_KEY_V || key == GLFW_KEY_B) {
            float signal = (key == GLFW_KEY_B) ? 1.0f : -1.0f;
            adjustValue(signal);
        }

        if (key == GLFW_KEY_C) {
            camera->toggleConstraints();
            std::cout << "Paredes Invisiveis: " << (camera->isUsingConstraints() ? "ATIVADAS" : "DESATIVADAS") << std::endl;
        }

        if (key == GLFW_KEY_N) *timeOfDay = 0.0f;
        if (key == GLFW_KEY_M) *timeOfDay = 0.5f;

        if (key == GLFW_KEY_P) printConfiguration();
    }

    int getEditMode() const { return editMode; }

private:
    void adjustValue(float signal) {
        switch(editMode) {
            case 1: camera->setYawMin(camera->getYawMin() + signal * 5.0f); 
                    std::cout << "YAW_MIN: " << camera->getYawMin() << std::endl; break;
            case 2: camera->setYawMax(camera->getYawMax() + signal * 5.0f); 
                    std::cout << "YAW_MAX: " << camera->getYawMax() << std::endl; break;
            case 3: camera->setMinX(camera->getMinX() + signal * 2.0f); 
                    std::cout << "MIN_X: " << camera->getMinX() << std::endl; break;
            case 4: camera->setMaxX(camera->getMaxX() + signal * 2.0f); 
                    std::cout << "MAX_X: " << camera->getMaxX() << std::endl; break;
            case 5: camera->setMinZ(camera->getMinZ() + signal * 2.0f); 
                    std::cout << "MIN_Z: " << camera->getMinZ() << std::endl; break;
            case 6: camera->setMaxZ(camera->getMaxZ() + signal * 2.0f); 
                    std::cout << "MAX_Z: " << camera->getMaxZ() << std::endl; break;
            case 7: camera->setMinY(camera->getMinY() + signal * 2.0f); 
                    std::cout << "MIN_Y: " << camera->getMinY() << std::endl; break;
            case 8: camera->setMaxY(camera->getMaxY() + signal * 2.0f); 
                    std::cout << "MAX_Y: " << camera->getMaxY() << std::endl; break;
            case 9: *envRotation += signal * 5.0f; 
                    std::cout << "Rotacao Ambiente: " << *envRotation << std::endl; break;
            case 10: camera->setPitchMin(camera->getPitchMin() + signal * 5.0f); 
                     std::cout << "PITCH_MIN (Baixo): " << camera->getPitchMin() << std::endl; break;
            case 11: camera->setPitchMax(camera->getPitchMax() + signal * 5.0f); 
                     std::cout << "PITCH_MAX (Cima): " << camera->getPitchMax() << std::endl; break;
        }
    }

    void printConfiguration() {
        glm::vec3 pos = camera->getPosition();
        std::cout << "\n=== FINAL CONFIG DATA ===" << std::endl;
        std::cout << "// Camera Start" << std::endl;
        std::cout << "glm::vec3 cameraPos = glm::vec3(" << pos.x << "f, " << pos.y << "f, " << pos.z << "f);" << std::endl;
        std::cout << "float yaw = " << camera->getYaw() << "f;" << std::endl;
        std::cout << "float pitch = " << camera->getPitch() << "f;" << std::endl;
        std::cout << "\n// Constraints" << std::endl;
        std::cout << "float YAW_MIN = " << camera->getYawMin() << "f;" << std::endl;
        std::cout << "float YAW_MAX = " << camera->getYawMax() << "f;" << std::endl;
        std::cout << "float PITCH_MIN = " << camera->getPitchMin() << "f;" << std::endl;
        std::cout << "float PITCH_MAX = " << camera->getPitchMax() << "f;" << std::endl;
        std::cout << "\n// Room" << std::endl;
        std::cout << "float ENV_ROTATION = " << *envRotation << "f;" << std::endl;
        std::cout << "float MIN_X = " << camera->getMinX() << "f;" << std::endl;
        std::cout << "float MAX_X = " << camera->getMaxX() << "f;" << std::endl;
        std::cout << "float MIN_Z = " << camera->getMinZ() << "f;" << std::endl;
        std::cout << "float MAX_Z = " << camera->getMaxZ() << "f;" << std::endl;
        std::cout << "float MIN_Y = " << camera->getMinY() << "f;" << std::endl;
        std::cout << "float MAX_Y = " << camera->getMaxY() << "f;" << std::endl;
        std::cout << "=================================\n" << std::endl;
    }
};

#endif