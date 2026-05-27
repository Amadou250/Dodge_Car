#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "MyShaders.h"
#include "Texture.h"
#include "ObjLoader.h"
#include "GameLogic.h"

// =========================================================
//  Render  —  owns all GPU resources and draws the scene
// =========================================================
class Render
{
public:
    Render();
    ~Render();

    bool init(int scrW, int scrH);   // load shaders, build meshes, gen textures
    void drawScene(const GameLogic& game, float scrW, float scrH);

private:
    // Shaders
    MyShaders* objShader = nullptr;   // main Phong + texture shader
    MyShaders* skyShader = nullptr;   // gradient sky background

    // Car OBJ model
    ObjLoader carModel;

    // Textures (procedurally generated, no image files needed)
    Texture texPlayerBody;      // textures/car_body_blue.png
    Texture texObsBodies[6];    // textures/car_body_red/orange/purple/green/yellow/pink.png
    Texture texWheel;           // textures/wheel.png
    Texture texRoad;            // textures/road.png
    Texture texGrass;           // textures/grass.png
    Texture texSidewalk;        // textures/sidewalk.png

    // GPU primitive meshes
    unsigned int cubeVAO, cubeVBO, cubeEBO;
    unsigned int skyVAO,  skyVBO,  skyEBO;

    // Helper: draw a scaled/positioned cube
    void drawBox(MyShaders* sh,
                 glm::vec3 pos, glm::vec3 scale, float rotY,
                 glm::vec3 color,
                 Texture* tex = nullptr,
                 float alpha = 1.f,
                 float specStr = 0.3f,
                 float shine = 32.f);

    // Draw the OBJ car (player or obstacle)
    void drawCar(MyShaders* sh,
                 glm::vec3 pos, bool isPlayer, float rotY,
                 glm::vec3 bodyColorTint,
                 float alpha = 1.f,
                 Texture* bodyTexOverride = nullptr);

    // Draw a tree
    void drawTree(MyShaders* sh, const Tree& t);

    void buildCubeMesh();
    void buildSkyQuad();

    // Lighting / camera shared state
    glm::vec3 lightDir  = glm::vec3(-0.4f, -1.f, -0.6f);
    glm::vec3 lightColor= glm::vec3( 1.f,  0.95f, 0.90f);
    glm::vec3 fogColor  = glm::vec3( 0.76f, 0.86f, 0.95f);
};
