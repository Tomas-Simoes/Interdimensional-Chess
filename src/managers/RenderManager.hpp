#ifndef RENDER_MANAGER_H
#define RENDER_MANAGER_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>
#include "../../common/shader.hpp"
#include "../SceneObject.cpp"
#include "../managers/ChessManager.hpp"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct LightData {
    glm::vec3 direction;
    glm::vec3 color;
    glm::vec3 ambientColor;
    float intensity;
};

struct SkyboxColors {
    glm::vec3 topColor;
    glm::vec3 horizonColor;
    glm::vec3 bottomColor;
};

class RenderManager {
private:
    GLuint programID;
    GLuint skyboxProgramID;
    GLuint skyboxVAO, skyboxVBO;
    GLuint debugVAO, debugVBO;
    
    int windowWidth, windowHeight;

public:
    RenderManager(int width, int height, const std::string& basePath) 
        : windowWidth(width), windowHeight(height) {
        
        programID = LoadShaders(
            (basePath + "shaders/3D.vert").c_str(), 
            (basePath + "shaders/3D.frag").c_str()
        );
        skyboxProgramID = LoadShaders(
            (basePath + "shaders/skybox.vert").c_str(), 
            (basePath + "shaders/skybox.frag").c_str()
        );
        
        initSkybox();
        initDebugCube();
    }

    void render(const std::vector<SceneObject>& assets, 
                const ChessManager& chessManager,
                const glm::mat4& view,
                const glm::mat4& projection,
                const glm::vec3& cameraPos,
                float timeOfDay,
                float envRotation,
                bool showDebugBox,
                float minX, float maxX, float minY, float maxY, float minZ, float maxZ) {
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        drawSkybox(view, projection, timeOfDay);
        
        if (showDebugBox) {
            drawDebugConstraints(view, projection, minX, maxX, minY, maxY, minZ, maxZ);
        }

        LightData light = calculateDayNightLighting(timeOfDay);
        setupLighting(light, cameraPos, view, projection);

        glm::mat4 boardMatrix = createBoardMatrix(chessManager);
        renderAssets(assets, chessManager, boardMatrix, envRotation, projection, view);
        renderPieces(assets, chessManager, boardMatrix, projection, view);
    }

    void cleanup() {
        glDeleteVertexArrays(1, &skyboxVAO);
        glDeleteBuffers(1, &skyboxVBO);
        glDeleteVertexArrays(1, &debugVAO);
        glDeleteBuffers(1, &debugVBO);
        glDeleteProgram(programID);
        glDeleteProgram(skyboxProgramID);
    }

    GLuint getProgramID() const { return programID; }

private:
    void initSkybox() {
        float skyboxVertices[] = {
            -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 
            1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f,
            -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 
            -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f,
            1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 
            1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f,
            -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 
            1.0f, 1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f,
            -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 
            1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f,
            -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 
            1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f
        };
        glGenVertexArrays(1, &skyboxVAO);
        glGenBuffers(1, &skyboxVBO);
        glBindVertexArray(skyboxVAO);
        glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glBindVertexArray(0);
    }

    void initDebugCube() {
        float vertices[] = {
            -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  
            0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f,
            -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,  
            0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f, -0.5f,  0.5f,
            -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f, 
            -0.5f, -0.5f, -0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,
            0.5f,  0.5f,  0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  
            0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,
            -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  
            0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f,
            -0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  
            0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f
        };
        glGenVertexArrays(1, &debugVAO);
        glGenBuffers(1, &debugVBO);
        glBindVertexArray(debugVAO);
        glBindBuffer(GL_ARRAY_BUFFER, debugVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glBindVertexArray(0);
    }

    LightData calculateDayNightLighting(float time) {
        LightData light;
        float sunAngle = (time - 0.25f) * 2.0f * M_PI;
        light.direction = glm::normalize(glm::vec3(cos(sunAngle), sin(sunAngle), sin(sunAngle) * 0.2f));
        light.color = glm::vec3(1.0f, 0.95f, 0.9f);
        light.intensity = 1.0f;
        light.ambientColor = glm::vec3(0.2f, 0.2f, 0.2f);
        return light;
    }

    SkyboxColors calculateSkyboxColors(float time) {
        return { 
            glm::vec3(0.3f, 0.6f, 1.0f), 
            glm::vec3(0.6f, 0.8f, 1.0f), 
            glm::vec3(0.8f, 0.9f, 1.0f) 
        };
    }

    void drawSkybox(const glm::mat4& view, const glm::mat4& projection, float timeOfDay) {
        glDepthFunc(GL_LEQUAL);
        glUseProgram(skyboxProgramID);
        glm::mat4 viewNoTranslation = glm::mat4(glm::mat3(view));
        glUniformMatrix4fv(glGetUniformLocation(skyboxProgramID, "view"), 1, GL_FALSE, &viewNoTranslation[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(skyboxProgramID, "projection"), 1, GL_FALSE, &projection[0][0]);
        
        SkyboxColors sky = calculateSkyboxColors(timeOfDay);
        glUniform3fv(glGetUniformLocation(skyboxProgramID, "topColor"), 1, &sky.topColor[0]);
        glUniform3fv(glGetUniformLocation(skyboxProgramID, "horizonColor"), 1, &sky.horizonColor[0]);
        glUniform3fv(glGetUniformLocation(skyboxProgramID, "bottomColor"), 1, &sky.bottomColor[0]);
        
        glBindVertexArray(skyboxVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);
    }

    void drawDebugConstraints(const glm::mat4& view, const glm::mat4& projection,
                              float minX, float maxX, float minY, float maxY, float minZ, float maxZ) {
        glUseProgram(programID);
        glUniformMatrix4fv(glGetUniformLocation(programID, "view"), 1, GL_FALSE, &view[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(programID, "projection"), 1, GL_FALSE, &projection[0][0]);
        glUniform1i(glGetUniformLocation(programID, "useTexture"), 0);
        
        glm::vec3 redColor(1.0f, 0.0f, 0.0f);
        glUniform3fv(glGetUniformLocation(programID, "ambientColor"), 1, &redColor[0]);
        glUniform3fv(glGetUniformLocation(programID, "lightColor"), 1, &redColor[0]);
        glUniform1f(glGetUniformLocation(programID, "lightIntensity"), 1.0f);

        float width = maxX - minX;
        float height = maxY - minY;
        float depth = maxZ - minZ;
        float centerX = (minX + maxX) / 2.0f;
        float centerY = (minY + maxY) / 2.0f;
        float centerZ = (minZ + maxZ) / 2.0f;

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(centerX, centerY, centerZ));
        model = glm::scale(model, glm::vec3(width, height, depth));

        glUniformMatrix4fv(glGetUniformLocation(programID, "model"), 1, GL_FALSE, &model[0][0]);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glLineWidth(2.0f);
        glBindVertexArray(debugVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glLineWidth(1.0f);
    }

    void setupLighting(const LightData& light, const glm::vec3& cameraPos,
                       const glm::mat4& view, const glm::mat4& projection) {
        glUseProgram(programID);
        glUniform3fv(glGetUniformLocation(programID, "lightDir"), 1, &light.direction[0]);
        glUniform3fv(glGetUniformLocation(programID, "lightColor"), 1, &light.color[0]);
        glUniform1f(glGetUniformLocation(programID, "lightIntensity"), light.intensity);
        glUniform3fv(glGetUniformLocation(programID, "ambientColor"), 1, &light.ambientColor[0]);
        glUniform3fv(glGetUniformLocation(programID, "viewPos"), 1, &cameraPos[0]);
        glUniformMatrix4fv(glGetUniformLocation(programID, "view"), 1, GL_FALSE, &view[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(programID, "projection"), 1, GL_FALSE, &projection[0][0]);
    }

    glm::mat4 createBoardMatrix(const ChessManager& manager) {
        // RESTORED: Original board transformation
        glm::mat4 boardMatrix = glm::mat4(1.0f);
        boardMatrix = glm::translate(boardMatrix, glm::vec3(manager.BOARD_OFFSETX, manager.BOARD_HEIGHT, manager.BOARD_OFFSETZ));
        boardMatrix = glm::rotate(boardMatrix, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        boardMatrix = glm::rotate(boardMatrix, glm::radians(-35.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        return boardMatrix;
    }

    void renderAssets(const std::vector<SceneObject>& assets, const ChessManager& manager,
                      const glm::mat4& boardMatrix, float envRotation, 
                      const glm::mat4& projection, const glm::mat4& view) {
        for (const auto& obj : assets) {
            glm::mat4 model = glm::mat4(1.0f);
            bool shouldDraw = false;

            if (obj.objectName == "ChessBoard") {
                model = boardMatrix;
                shouldDraw = true;
            } else if (obj.objectName == "Enviroment") {
                // RESTORED: Original environment transformation
                model = glm::translate(model, glm::vec3(0.0f, -20.0f, 0.0f));
                model = glm::rotate(model, glm::radians(envRotation), glm::vec3(0.0f, 1.0f, 0.0f));
                model = glm::scale(model, glm::vec3(1.0f));
                shouldDraw = true;
            }

            if (shouldDraw) {
                renderObject(obj, model, projection, view);
            }
        }
    }

    void renderPieces(const std::vector<SceneObject>& assets, const ChessManager& manager,
                      const glm::mat4& boardMatrix, const glm::mat4& projection, const glm::mat4& view) {
        const std::vector<ChessPiece>& pieces = manager.getActivePieces();
        
        for (const auto& piece : pieces) {
            if (!piece.isAlive) continue;

            std::string modelName = piece.getModelName();
            const SceneObject* modelToDraw = nullptr;
            
            for (const auto& asset : assets) {
                if (asset.objectName == modelName) {
                    modelToDraw = &asset;
                    break;
                }
            }
            
            if (!modelToDraw) continue;

            glm::vec3 localPos = manager.get3DPosition(piece);
            glm::mat4 model = boardMatrix;
            model = glm::translate(model, localPos);
            
            if (piece.team == BLACK) {
                model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f));
            }

            renderObject(*modelToDraw, model, projection, view);
        }
    }

    void renderObject(const SceneObject& obj, const glm::mat4& model, 
                      const glm::mat4& projection, const glm::mat4& view) {
        glUniformMatrix4fv(glGetUniformLocation(programID, "model"), 1, GL_FALSE, &model[0][0]);
        glm::mat4 mvp = projection * view * model;
        glUniformMatrix4fv(glGetUniformLocation(programID, "mvp"), 1, GL_FALSE, &mvp[0][0]);

        for (const auto& mesh : obj.subMeshes) {
            if (mesh.vertices.empty()) continue;

            if (mesh.diffuseTexID != 0) {
                glUniform1i(glGetUniformLocation(programID, "useTexture"), 1);
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, mesh.diffuseTexID);
                glUniform1i(glGetUniformLocation(programID, "diffuseTex"), 0);
            } else {
                glUniform1i(glGetUniformLocation(programID, "useTexture"), 0);
            }

            glBindVertexArray(mesh.VAO);
            glDrawArrays(GL_TRIANGLES, 0, mesh.vertices.size() / 3);
            glBindVertexArray(0);
        }
    }
};

#endif