#ifndef CHESS_MANAGER_H
#define CHESS_MANAGER_H

#include <vector>
#include <string>
#include <iostream>
#include <glm/glm.hpp>

enum PieceType { PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING, NONE };
enum Team { WHITE, BLACK };

struct ChessPiece {
    PieceType type;
    Team team;
    int gridX, gridZ; 
    int level; 
    bool isAlive;
    
    std::string getModelName() const {
        std::string colorPrefix = (team == WHITE) ? "gold_" : "silver_";
        std::string pieceName = "";
        switch (type) {
            case PAWN: pieceName = "pawn"; break;
            case ROOK: pieceName = "rook"; break;
            case KNIGHT: pieceName = "knight"; break;
            case BISHOP: pieceName = "bishop"; break;
            case QUEEN: pieceName = "queen"; break;
            case KING: pieceName = "king"; break;
            default: return "";
        }
        return colorPrefix + pieceName;
    }
};

class ChessManager {
private:
    std::vector<ChessPiece> activePieces;
    Team currentTurn;

public:
    float SQUARE_SIZE = 5.0f;
    
    // Global Board Position (Used in Main to move the Parent Board)
    float BOARD_HEIGHT = -37.5f; 
    float BOARD_OFFSETX = -32.0f;
    float BOARD_OFFSETZ = 20.0f;

    // Internal Offsets (Relative to Board Center 0,0,0)
    float GLOBAL_OFFSET_X = -17.5f; 
    float GLOBAL_OFFSET_Y = -12.5f;   
    float GLOBAL_OFFSET_Z = -17.0f; 
    float LEVEL_HEIGHT    = 17.5f;

    // Wings Offsets
    float W_WINGS_Y = 5.0f; 
    float B_WINGS_Y = 25.0f;
    float WA_X = -25.0f; float WA_Z = -17.0f;
    float WH_X = 5.0f;   float WH_Z = -17.0f;
    float BA_X = -25.0f; float BA_Z = -25.0f;
    float BH_X = 5.0f;   float BH_Z = -25.0f;

    ChessManager() {
        currentTurn = WHITE;
        initializeBoard();
    }

    void initializeBoard() {
        activePieces.clear();
        addPiece(BISHOP, WHITE, 2, 0, 0); addPiece(QUEEN,  WHITE, 3, 0, 0);
        addPiece(KING,   WHITE, 4, 0, 0); addPiece(BISHOP, WHITE, 5, 0, 0);
        addPiece(PAWN, WHITE, 2, 1, 0);   addPiece(PAWN, WHITE, 3, 1, 0);
        addPiece(PAWN, WHITE, 4, 1, 0);   addPiece(PAWN, WHITE, 5, 1, 0);
        addPiece(ROOK,   WHITE, 0, 0, 1); addPiece(KNIGHT, WHITE, 1, 0, 1);
        addPiece(PAWN,   WHITE, 0, 1, 1); addPiece(PAWN,   WHITE, 1, 1, 1);
        addPiece(KNIGHT, WHITE, 6, 0, 1); addPiece(ROOK,   WHITE, 7, 0, 1);
        addPiece(PAWN,   WHITE, 6, 1, 1); addPiece(PAWN,   WHITE, 7, 1, 1);
        addPiece(BISHOP, BLACK, 2, 7, 2); addPiece(QUEEN,  BLACK, 3, 7, 2);
        addPiece(KING,   BLACK, 4, 7, 2); addPiece(BISHOP, BLACK, 5, 7, 2);
        addPiece(PAWN, BLACK, 2, 6, 2);   addPiece(PAWN, BLACK, 3, 6, 2);
        addPiece(PAWN, BLACK, 4, 6, 2);   addPiece(PAWN, BLACK, 5, 6, 2);
        addPiece(ROOK,   BLACK, 7, 7, 1); addPiece(KNIGHT, BLACK, 6, 7, 1);
        addPiece(PAWN,   BLACK, 7, 6, 1); addPiece(PAWN,   BLACK, 6, 6, 1);
        addPiece(KNIGHT, BLACK, 1, 7, 1); addPiece(ROOK,   BLACK, 0, 7, 1);
        addPiece(PAWN,   BLACK, 1, 6, 1); addPiece(PAWN,   BLACK, 0, 6, 1);
    }

    void addPiece(PieceType type, Team team, int x, int z, int lvl) {
        ChessPiece p; p.type = type; p.team = team; p.gridX = x; p.gridZ = z; p.level = lvl; p.isAlive = true;
        activePieces.push_back(p);
    }

    // === CHANGE: RETURNS LOCAL POSITION (Does not add BOARD_OFFSETs) ===
    glm::vec3 get3DPosition(const ChessPiece& piece) const {
        float x, y, z;
        float flippedZ = (7 - piece.gridZ); 
        bool isSideA = (piece.gridX <= 1); 
        bool isSideH = (piece.gridX >= 6); 

        if (isSideA || isSideH) {
            if (piece.team == WHITE) {
                y = W_WINGS_Y + GLOBAL_OFFSET_Y; 
                if (isSideA) { x = (piece.gridX * SQUARE_SIZE) + WA_X; z = (flippedZ * SQUARE_SIZE) + WA_Z; } 
                else         { x = (piece.gridX * SQUARE_SIZE) + WH_X; z = (flippedZ * SQUARE_SIZE) + WH_Z; }
            } else { 
                y = B_WINGS_Y + GLOBAL_OFFSET_Y; 
                if (isSideA) { x = (piece.gridX * SQUARE_SIZE) + BA_X; z = (flippedZ * SQUARE_SIZE) + BA_Z; } 
                else         { x = (piece.gridX * SQUARE_SIZE) + BH_X; z = (flippedZ * SQUARE_SIZE) + BH_Z; }
            }
        } else {
            x = (piece.gridX * SQUARE_SIZE) + GLOBAL_OFFSET_X;
            z = (flippedZ * SQUARE_SIZE) + GLOBAL_OFFSET_Z;
            float heightMultiplier = (piece.level == 2) ? 1.0f : 0.0f; 
            y = (heightMultiplier * LEVEL_HEIGHT) + GLOBAL_OFFSET_Y;
        }
        
        // Return relative to (0,0,0) so we can attach it to the parent board later
        return glm::vec3(x, y, z);
    }

    void movePiece(int idx, int x, int z, int l) { }
    const std::vector<ChessPiece>& getActivePieces() const { return activePieces; }
};

#endif