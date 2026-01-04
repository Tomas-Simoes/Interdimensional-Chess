#ifndef MODEL_MANAGER_H
#define MODEL_MANAGER_H

#include <vector>
#include <string>
#include "../SceneObject.cpp"

class ModelManager {
private:
    std::vector<SceneObject> assets;
    std::string basePath;

public:
    ModelManager(const std::string& path) : basePath(path) {}

    void loadAllModels() {
        // Environment
        assets.push_back(SceneObject(
            basePath + "models/enviroment/enviroment.obj", 
            "Enviroment", 
            basePath + "models/enviroment/"
        ));

        // Chess Board
        assets.push_back(SceneObject(
            basePath + "models/chess_board/chess_board.obj", 
            "ChessBoard", 
            basePath + "models/chess_board/"
        ));

        // Chess Pieces
        std::vector<std::string> pieceTypes = {"pawn", "rook", "knight", "bishop", "queen", "king"};
        std::vector<std::string> colors = {"gold", "silver"};

        for (const std::string& piece : pieceTypes) {
            for (const std::string& color : colors) {
                std::string filename = color + "_" + piece + ".obj";
                assets.push_back(SceneObject(
                    basePath + "models/chess_pieces/" + filename, 
                    color + "_" + piece, 
                    basePath + "models/chess_pieces/"
                ));
            }
        }

        // Load textures and transfer to GPU
        for (auto& obj : assets) {
            obj.loadTextures();
            obj.transferToGpuMemory();
        }
    }

    const std::vector<SceneObject>& getAssets() const {
        return assets;
    }

    void cleanup() {
        for (auto& obj : assets) {
            obj.cleanup();
        }
    }
};

#endif