#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>

// =========================================================
//  ObjLoader  —  Loads .obj files with:
//    v   (positions)
//    vt  (UV texture coordinates)
//    vn  (normals)
//    f   (faces, triangles and quads, fan-triangulated)
//    usemtl  (material group splitting)
// =========================================================

struct ObjVertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

// One draw call per material group
struct ObjSubMesh {
    std::string material;
    unsigned int VAO, VBO;
    int vertexCount;
};

class ObjLoader
{
public:
    std::vector<ObjSubMesh> subMeshes;
    bool loaded = false;

    ObjLoader() = default;
    ~ObjLoader();

    // Load .obj from path, returns true on success
    bool load(const std::string& path);

    // Render all sub-meshes (caller binds shader + sets model matrix)
    void draw() const;

    // Render only the sub-mesh for a given material name
    void drawMaterial(const std::string& matName) const;

    // Check if a material group exists
    bool hasMaterial(const std::string& matName) const;
};
