#include "ObjLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>

// -------------------------------------------------------
ObjLoader::~ObjLoader()
{
    for (auto& sm : subMeshes) {
        glDeleteVertexArrays(1, &sm.VAO);
        glDeleteBuffers(1, &sm.VBO);
    }
}

// -------------------------------------------------------
static void buildGPUBuffer(ObjSubMesh& sm,
                            const std::vector<ObjVertex>& verts)
{
    sm.vertexCount = (int)verts.size();
    glGenVertexArrays(1, &sm.VAO);
    glGenBuffers(1, &sm.VBO);

    glBindVertexArray(sm.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, sm.VBO);
    glBufferData(GL_ARRAY_BUFFER,
                 verts.size() * sizeof(ObjVertex),
                 verts.data(), GL_STATIC_DRAW);

    // layout 0: position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ObjVertex),
                          (void*)offsetof(ObjVertex, pos));
    glEnableVertexAttribArray(0);
    // layout 1: normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ObjVertex),
                          (void*)offsetof(ObjVertex, normal));
    glEnableVertexAttribArray(1);
    // layout 2: UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ObjVertex),
                          (void*)offsetof(ObjVertex, uv));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

// -------------------------------------------------------
bool ObjLoader::load(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ObjLoader] Cannot open: " << path << "\n";
        return false;
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> uvs;

    std::string currentMat = "default";
    std::unordered_map<std::string, std::vector<ObjVertex>> groups;

    auto parseFaceToken = [&](const std::string& token) -> ObjVertex {
        int pi = 0, ti = 0, ni = 0;
        std::istringstream ss(token);
        std::string p, t, n;
        std::getline(ss, p, '/');
        std::getline(ss, t, '/');
        std::getline(ss, n, '/');
        if (!p.empty()) pi = std::stoi(p);
        if (!t.empty()) ti = std::stoi(t);
        if (!n.empty()) ni = std::stoi(n);

        ObjVertex v;
        v.pos    = (pi > 0 && pi <= (int)positions.size()) ? positions[pi-1] : glm::vec3(0);
        v.uv     = (ti > 0 && ti <= (int)uvs.size())       ? uvs[ti-1]       : glm::vec2(0);
        v.normal = (ni > 0 && ni <= (int)normals.size())    ? normals[ni-1]   : glm::vec3(0,1,0);
        return v;
    };

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ls(line);
        std::string tok;
        ls >> tok;

        if (tok == "v") {
            glm::vec3 p; ls >> p.x >> p.y >> p.z;
            positions.push_back(p);
        }
        else if (tok == "vt") {
            glm::vec2 uv; ls >> uv.x >> uv.y;
            uvs.push_back(uv);
        }
        else if (tok == "vn") {
            glm::vec3 n; ls >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (tok == "usemtl" || tok == "g") {
            ls >> currentMat;
        }
        else if (tok == "f") {
            std::vector<std::string> fToks;
            std::string ft;
            while (ls >> ft) fToks.push_back(ft);

            // Fan triangulation for quads and polygons
            for (int i = 1; i + 1 < (int)fToks.size(); i++) {
                groups[currentMat].push_back(parseFaceToken(fToks[0]));
                groups[currentMat].push_back(parseFaceToken(fToks[i]));
                groups[currentMat].push_back(parseFaceToken(fToks[i+1]));
            }
        }
    }

    // Upload each material group to GPU
    for (auto& [mat, verts] : groups) {
        if (verts.empty()) continue;
        ObjSubMesh sm;
        sm.material = mat;
        buildGPUBuffer(sm, verts);
        subMeshes.push_back(sm);
    }

    loaded = !subMeshes.empty();
    std::cout << "[ObjLoader] Loaded: " << path
              << "  (" << subMeshes.size() << " material groups, "
              << positions.size() << " vertices)\n";
    return loaded;
}

// -------------------------------------------------------
void ObjLoader::draw() const
{
    for (const auto& sm : subMeshes) {
        glBindVertexArray(sm.VAO);
        glDrawArrays(GL_TRIANGLES, 0, sm.vertexCount);
    }
    glBindVertexArray(0);
}

// -------------------------------------------------------
void ObjLoader::drawMaterial(const std::string& matName) const
{
    for (const auto& sm : subMeshes) {
        if (sm.material == matName) {
            glBindVertexArray(sm.VAO);
            glDrawArrays(GL_TRIANGLES, 0, sm.vertexCount);
            glBindVertexArray(0);
            return;
        }
    }
}

// -------------------------------------------------------
bool ObjLoader::hasMaterial(const std::string& matName) const
{
    for (const auto& sm : subMeshes) {
        if (sm.material == matName) return true;
    }
    return false;
}
