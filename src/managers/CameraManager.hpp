#ifndef CAMERA_MANAGER_H
#define CAMERA_MANAGER_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

class CameraManager {
private:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    
    float yaw;
    float pitch;
    float lastX, lastY;
    bool firstMouse;
    
    // Constraints
    bool useConstraints;
    float yawMin, yawMax;
    float pitchMin, pitchMax;
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;

public:
    CameraManager(glm::vec3 pos, float initialYaw, float initialPitch, float screenWidth, float screenHeight) 
        : position(pos), 
          front(glm::vec3(0.0f, 0.0f, -1.0f)),
          up(glm::vec3(0.0f, 1.0f, 0.0f)),
          yaw(initialYaw),
          pitch(initialPitch),
          lastX(screenWidth / 2.0f),
          lastY(screenHeight / 2.0f),
          firstMouse(true),
          useConstraints(true),
          yawMin(-68.0f),
          yawMax(-20.0f),
          pitchMin(-79.0f),
          pitchMax(-21.0f),
          minX(-70.0f),
          maxX(10.0f),
          minY(-23.0f),
          maxY(34.0f),
          minZ(-10.0f),
          maxZ(78.0f)
    {
        updateCameraVectors();
    }

    void moveForward(float speed) {
        glm::vec3 nextPos = position + speed * front;
        applyConstraints(nextPos);
        position = nextPos;
    }

    void moveBackward(float speed) {
        glm::vec3 nextPos = position - speed * front;
        applyConstraints(nextPos);
        position = nextPos;
    }

    void moveLeft(float speed) {
        glm::vec3 nextPos = position - glm::normalize(glm::cross(front, up)) * speed;
        applyConstraints(nextPos);
        position = nextPos;
    }

    void moveRight(float speed) {
        glm::vec3 nextPos = position + glm::normalize(glm::cross(front, up)) * speed;
        applyConstraints(nextPos);
        position = nextPos;
    }

    void moveUp(float speed) {
        glm::vec3 nextPos = position + up * speed;
        applyConstraints(nextPos);
        position = nextPos;
    }

    void moveDown(float speed) {
        glm::vec3 nextPos = position - up * speed;
        applyConstraints(nextPos);
        position = nextPos;
    }

    void processMouse(float xpos, float ypos, float sensitivity = 0.1f) {
        if (firstMouse) {
            lastX = xpos;
            lastY = ypos;
            firstMouse = false;
            return;
        }

        float xoffset = (xpos - lastX) * sensitivity;
        float yoffset = (lastY - ypos) * sensitivity;
        lastX = xpos;
        lastY = ypos;

        yaw += xoffset;
        pitch += yoffset;

        if (useConstraints) {
            pitch = std::max(pitchMin, std::min(pitchMax, pitch));
            yaw = std::max(yawMin, std::min(yawMax, yaw));
        } else {
            pitch = std::max(-89.0f, std::min(89.0f, pitch));
        }

        updateCameraVectors();
    }

    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, position + front, up);
    }

    glm::vec3 getPosition() const { return position; }
    glm::vec3 getFront() const { return front; }
    float getYaw() const { return yaw; }
    float getPitch() const { return pitch; }

    // Constraint editing
    void setYawMin(float value) { yawMin = value; }
    void setYawMax(float value) { yawMax = value; }
    void setPitchMin(float value) { pitchMin = value; }
    void setPitchMax(float value) { pitchMax = value; }
    void setMinX(float value) { minX = value; }
    void setMaxX(float value) { maxX = value; }
    void setMinY(float value) { minY = value; }
    void setMaxY(float value) { maxY = value; }
    void setMinZ(float value) { minZ = value; }
    void setMaxZ(float value) { maxZ = value; }

    float getYawMin() const { return yawMin; }
    float getYawMax() const { return yawMax; }
    float getPitchMin() const { return pitchMin; }
    float getPitchMax() const { return pitchMax; }
    float getMinX() const { return minX; }
    float getMaxX() const { return maxX; }
    float getMinY() const { return minY; }
    float getMaxY() const { return maxY; }
    float getMinZ() const { return minZ; }
    float getMaxZ() const { return maxZ; }

    void toggleConstraints() { 
        useConstraints = !useConstraints; 
    }
    bool isUsingConstraints() const { return useConstraints; }

private:
    void updateCameraVectors() {
        glm::vec3 newFront;
        newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        newFront.y = sin(glm::radians(pitch));
        newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        front = glm::normalize(newFront);
    }

    void applyConstraints(glm::vec3& pos) {
        if (useConstraints) {
            pos.x = std::max(minX, std::min(maxX, pos.x));
            pos.y = std::max(minY, std::min(maxY, pos.y));
            pos.z = std::max(minZ, std::min(maxZ, pos.z));
        }
    }
};

#endif