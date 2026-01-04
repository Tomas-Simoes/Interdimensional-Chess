#ifndef SCENE_OBJECT_H
#define SCENE_OBJECT_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

#include <GL/glew.h>
#include <glm/glm.hpp>

// Only define implementations if they aren't defined elsewhere
#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "../common/stb_image.h"
#endif

#ifndef TINYOBJLOADER_IMPLEMENTATION
#define TINYOBJLOADER_IMPLEMENTATION
#include "../common/tiny_obj_loader.h"
#endif

// A SubMesh holds the geometry for ONE material
struct SubMesh {
    std::vector<float> vertices;
    std::vector<float> normals;
    std::vector<float> texCoords;
    std::vector<float> colors;

    GLuint VAO = 0;
    GLuint VBO_vertices = 0, VBO_normals = 0, VBO_texcoords = 0, VBO_colors = 0;
    
    GLuint diffuseTexID = 0;
    std::string textureName; // For debugging
};

class SceneObject
{
public:
    std::vector<SubMesh> subMeshes; // We now have a list of meshes, not just one
    std::string objectName;

    // Bounding box data (Global for the whole object)
    float minX, minY, minZ;
    float maxX, maxY, maxZ;
    float centerX, centerY, centerZ;
    float maxSize;

    SceneObject(const std::string &path, const std::string name, const std::string basePath)
    {
        objectName = name;

        tinyobj::attrib_t attrib;
        std::vector<tinyobj::shape_t> shapes;
        std::vector<tinyobj::material_t> materials;
        std::string warn, err;

        // Load OBJ. Important: Pass basePath so it finds the .mtl file!
        bool ok = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path.c_str(), basePath.c_str());

        if (!warn.empty()) std::cout << "WARN: " << warn << std::endl;
        if (!err.empty()) std::cout << "ERR: " << err << std::endl;
        if (!ok) {
            std::cerr << "Failed to load OBJ: " << path << "\n";
            return;
        }

        // Initialize Bounding Box
        minX = 1e10; minY = 1e10; minZ = 1e10;
        maxX = -1e10; maxY = -1e10; maxZ = -1e10;

        // Resize subMeshes to match the number of materials found
        // If no materials, we create at least 1 default mesh
        if (materials.empty()) {
            subMeshes.resize(1);
        } else {
            subMeshes.resize(materials.size());
        }

        // --- Geometry Sorting ---
        for (const auto &shape : shapes)
        {
            size_t index_offset = 0;

            // Iterate over all faces
            for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++)
            {
                size_t fv = shape.mesh.num_face_vertices[f];

                // Which material does this face use?
                int material_id = shape.mesh.material_ids[f];
                
                // If material_id is -1 (invalid), put it in the first submesh (0)
                int meshIndex = (material_id < 0) ? 0 : material_id;

                // FIX FOR SIGN COMPARE WARNING: Cast material_id to size_t safely
                glm::vec3 faceColor(0.8f, 0.8f, 0.8f);
                if (material_id >= 0 && static_cast<size_t>(material_id) < materials.size()) {
                    faceColor = glm::vec3(materials[material_id].diffuse[0],
                                          materials[material_id].diffuse[1],
                                          materials[material_id].diffuse[2]);
                }

                // Process vertices for this face
                for (size_t v = 0; v < fv; v++)
                {
                    tinyobj::index_t idx = shape.mesh.indices[index_offset + v];

                    // Position
                    float vx = attrib.vertices[3 * idx.vertex_index + 0];
                    float vy = attrib.vertices[3 * idx.vertex_index + 1];
                    float vz = attrib.vertices[3 * idx.vertex_index + 2];

                    subMeshes[meshIndex].vertices.push_back(vx);
                    subMeshes[meshIndex].vertices.push_back(vy);
                    subMeshes[meshIndex].vertices.push_back(vz);

                    // Update Global Bounding Box
                    minX = std::min(minX, vx); maxX = std::max(maxX, vx);
                    minY = std::min(minY, vy); maxY = std::max(maxY, vy);
                    minZ = std::min(minZ, vz); maxZ = std::max(maxZ, vz);

                    // Normal
                    if (idx.normal_index >= 0) {
                        subMeshes[meshIndex].normals.push_back(attrib.normals[3 * idx.normal_index + 0]);
                        subMeshes[meshIndex].normals.push_back(attrib.normals[3 * idx.normal_index + 1]);
                        subMeshes[meshIndex].normals.push_back(attrib.normals[3 * idx.normal_index + 2]);
                    } else {
                        subMeshes[meshIndex].normals.push_back(0.0f); 
                        subMeshes[meshIndex].normals.push_back(1.0f); 
                        subMeshes[meshIndex].normals.push_back(0.0f);
                    }

                    // TexCoord
                    if (idx.texcoord_index >= 0) {
                        subMeshes[meshIndex].texCoords.push_back(attrib.texcoords[2 * idx.texcoord_index + 0]);
                        subMeshes[meshIndex].texCoords.push_back(attrib.texcoords[2 * idx.texcoord_index + 1]);
                    } else {
                        subMeshes[meshIndex].texCoords.push_back(0.0f); 
                        subMeshes[meshIndex].texCoords.push_back(0.0f);
                    }

                    // Color
                    subMeshes[meshIndex].colors.push_back(faceColor.r);
                    subMeshes[meshIndex].colors.push_back(faceColor.g);
                    subMeshes[meshIndex].colors.push_back(faceColor.b);
                }
                index_offset += fv;
            }
        }

        // Calculate Center and Size
        centerX = (minX + maxX) / 2.0f;
        centerY = (minY + maxY) / 2.0f;
        centerZ = (minZ + maxZ) / 2.0f;

        float sizeX = maxX - minX;
        float sizeY = maxY - minY;
        float sizeZ = maxZ - minZ;
        maxSize = std::max(sizeX, std::max(sizeY, sizeZ));

        std::cout << "\n[" << name << "] Processing..." << std::endl;
        std::cout << "   SubMeshes (Materials): " << subMeshes.size() << std::endl;

        // Center all vertices in all submeshes
        for (auto &mesh : subMeshes) {
            for (size_t i = 0; i < mesh.vertices.size(); i += 3) {
                mesh.vertices[i + 0] -= centerX;
                mesh.vertices[i + 1] -= centerY;
                mesh.vertices[i + 2] -= centerZ;
            }
        }

        // --- Store Texture Names (SMARTER LOGIC) ---
        for (size_t i = 0; i < materials.size(); i++) {
            if (i < subMeshes.size() && !materials[i].diffuse_texname.empty()) {
                std::string texName = materials[i].diffuse_texname;
                std::string fullPath;

                // Check if path is absolute (starts with / on Linux/Mac or X:\ on Windows)
                bool isAbsolute = false;
                if (texName.size() > 0 && (texName[0] == '/' || texName[0] == '\\')) isAbsolute = true;
                if (texName.size() > 1 && texName[1] == ':') isAbsolute = true; // Windows drive letter

                if (isAbsolute) {
                    // Use the absolute path directly as written in the MTL
                    fullPath = texName;
                } else {
                    // It is relative, append the base path provided in main()
                    fullPath = basePath + texName;
                }

                subMeshes[i].textureName = fullPath;
                
                // Debug print to see exactly what path we are trying to load
                // std::cout << "DEBUG: Material [" << materials[i].name << "] -> " << fullPath << std::endl;
            }
        }
    }

    GLuint loadTextureFromFile(const std::string &path)
    {
        int width, height, channels;
        // Flip texture vertically for OpenGL
        stbi_set_flip_vertically_on_load(true); 
        
        unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, 0);
        if (!data) {
            std::cerr << "   FAILED loading texture: " << path << std::endl;
            return 0;
        }

        GLuint texID;
        glGenTextures(1, &texID);
        glBindTexture(GL_TEXTURE_2D, texID);

        GLenum format = GL_RGB;
        if (channels == 1) format = GL_RED;
        else if (channels == 3) format = GL_RGB;
        else if (channels == 4) format = GL_RGBA;

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
        std::cout << "   Texture loaded: " << path << std::endl;
        return texID;
    }

    void loadTextures()
    {
        std::cout << "Loading textures for [" << objectName << "]..." << std::endl;
        for (auto &mesh : subMeshes) {
            if (!mesh.textureName.empty()) {
                mesh.diffuseTexID = loadTextureFromFile(mesh.textureName);
            }
        }
    }

    void transferToGpuMemory()
    {
        for (auto &mesh : subMeshes)
        {
            if (mesh.vertices.empty()) continue;

            glGenVertexArrays(1, &mesh.VAO);
            glBindVertexArray(mesh.VAO);

            glGenBuffers(1, &mesh.VBO_vertices);
            glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO_vertices);
            glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void *)0);
            glEnableVertexAttribArray(0);

            glGenBuffers(1, &mesh.VBO_normals);
            glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO_normals);
            glBufferData(GL_ARRAY_BUFFER, mesh.normals.size() * sizeof(float), mesh.normals.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void *)0);
            glEnableVertexAttribArray(1);

            glGenBuffers(1, &mesh.VBO_colors);
            glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO_colors);
            glBufferData(GL_ARRAY_BUFFER, mesh.colors.size() * sizeof(float), mesh.colors.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (void *)0);
            glEnableVertexAttribArray(2);

            glGenBuffers(1, &mesh.VBO_texcoords);
            glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO_texcoords);
            glBufferData(GL_ARRAY_BUFFER, mesh.texCoords.size() * sizeof(float), mesh.texCoords.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 0, (void *)0);
            glEnableVertexAttribArray(3);

            glBindVertexArray(0);
        }
        std::cout << "   GPU Upload complete." << std::endl;
    }

    void cleanup() {
        for (auto &mesh : subMeshes) {
            glDeleteBuffers(1, &mesh.VBO_vertices);
            glDeleteBuffers(1, &mesh.VBO_normals);
            glDeleteBuffers(1, &mesh.VBO_colors);
            glDeleteBuffers(1, &mesh.VBO_texcoords);
            glDeleteVertexArrays(1, &mesh.VAO);
            if (mesh.diffuseTexID) glDeleteTextures(1, &mesh.diffuseTexID);
        }
    }
};

#endif