#include "Render.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <algorithm>

// =========================================================
//  CUBE GEOMETRY  (pos + normal + uv per vertex)
// =========================================================
static const float CUBE_VERTS[] = {
    // pos              normal        uv
    // +Z face
    -0.5f,-0.5f, 0.5f,  0,0,1,  0,0,
     0.5f,-0.5f, 0.5f,  0,0,1,  1,0,
     0.5f, 0.5f, 0.5f,  0,0,1,  1,1,
    -0.5f, 0.5f, 0.5f,  0,0,1,  0,1,
    // -Z face
     0.5f,-0.5f,-0.5f,  0,0,-1, 0,0,
    -0.5f,-0.5f,-0.5f,  0,0,-1, 1,0,
    -0.5f, 0.5f,-0.5f,  0,0,-1, 1,1,
     0.5f, 0.5f,-0.5f,  0,0,-1, 0,1,
    // -X face
    -0.5f,-0.5f,-0.5f, -1,0,0,  0,0,
    -0.5f,-0.5f, 0.5f, -1,0,0,  1,0,
    -0.5f, 0.5f, 0.5f, -1,0,0,  1,1,
    -0.5f, 0.5f,-0.5f, -1,0,0,  0,1,
    // +X face
     0.5f,-0.5f, 0.5f,  1,0,0,  0,0,
     0.5f,-0.5f,-0.5f,  1,0,0,  1,0,
     0.5f, 0.5f,-0.5f,  1,0,0,  1,1,
     0.5f, 0.5f, 0.5f,  1,0,0,  0,1,
    // +Y face
    -0.5f, 0.5f, 0.5f,  0,1,0,  0,0,
     0.5f, 0.5f, 0.5f,  0,1,0,  1,0,
     0.5f, 0.5f,-0.5f,  0,1,0,  1,1,
    -0.5f, 0.5f,-0.5f,  0,1,0,  0,1,
    // -Y face
    -0.5f,-0.5f,-0.5f,  0,-1,0, 0,0,
     0.5f,-0.5f,-0.5f,  0,-1,0, 1,0,
     0.5f,-0.5f, 0.5f,  0,-1,0, 1,1,
    -0.5f,-0.5f, 0.5f,  0,-1,0, 0,1,
};
static const unsigned int CUBE_IDX[] = {
    0,1,2,2,3,0,   4,5,6,6,7,4,
    8,9,10,10,11,8, 12,13,14,14,15,12,
    16,17,18,18,19,16, 20,21,22,22,23,20,
};

// =========================================================
Render::Render()
    : cubeVAO(0), cubeVBO(0), cubeEBO(0)
    , skyVAO(0),  skyVBO(0),  skyEBO(0)
{}

Render::~Render()
{
    delete objShader;
    delete skyShader;
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &cubeEBO);
    glDeleteVertexArrays(1, &skyVAO);
    glDeleteBuffers(1, &skyVBO);
    glDeleteBuffers(1, &skyEBO);
}

// =========================================================
bool Render::init(int scrW, int scrH)
{
    (void)scrW; (void)scrH;

    // --- Shaders (loaded from external files) ---
    objShader = new MyShaders("shaders/object.vert", "shaders/object.frag");
    skyShader = new MyShaders("shaders/sky.vert",    "shaders/sky.frag");
    if (!objShader->ID || !skyShader->ID) {
        std::cerr << "[Render] Shader load failed!\n";
        return false;
    }

    // --- Load OBJ model ---
    if (!carModel.load("models/car.obj"))
        std::cerr << "[Render] car.obj not loaded — using cube fallback\n";

    // --- Load textures from PNG files in textures/ folder (stb_image) ---
    texPlayerBody  .loadFromFile("textures/car_body_blue.png",   false);
    texObsBodies[0].loadFromFile("textures/car_body_red.png",    false);
    texObsBodies[1].loadFromFile("textures/car_body_orange.png", false);
    texObsBodies[2].loadFromFile("textures/car_body_purple.png", false);
    texObsBodies[3].loadFromFile("textures/car_body_green.png",  false);
    texObsBodies[4].loadFromFile("textures/car_body_yellow.png", false);
    texObsBodies[5].loadFromFile("textures/car_body_pink.png",   false);
    texWheel       .loadFromFile("textures/wheel.png",           false);
    texRoad        .loadFromFile("textures/road.png",            true);
    texGrass       .loadFromFile("textures/grass.png",           true);
    texSidewalk    .loadFromFile("textures/sidewalk.png",        true);

    // --- Build meshes ---
    buildCubeMesh();
    buildSkyQuad();

    return true;
}

// =========================================================
void Render::buildCubeMesh()
{
    glGenVertexArrays(1,&cubeVAO);
    glGenBuffers(1,&cubeVBO);
    glGenBuffers(1,&cubeEBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(CUBE_VERTS), CUBE_VERTS, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(CUBE_IDX), CUBE_IDX, GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*4,(void*)0);       glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8*4,(void*)(3*4));   glEnableVertexAttribArray(1);
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8*4,(void*)(6*4));   glEnableVertexAttribArray(2);
    glBindVertexArray(0);
}

void Render::buildSkyQuad()
{
    static const float   sv[] = {-1,-1, 1,-1, 1,1, -1,1};
    static const unsigned int si[] = {0,1,2,2,3,0};
    glGenVertexArrays(1,&skyVAO);
    glGenBuffers(1,&skyVBO);
    glGenBuffers(1,&skyEBO);
    glBindVertexArray(skyVAO);
    glBindBuffer(GL_ARRAY_BUFFER,skyVBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(sv),sv,GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,skyEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(si),si,GL_STATIC_DRAW);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*4,(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

// =========================================================
//  drawBox  —  renders a unit cube scaled/translated/rotated
// =========================================================
void Render::drawBox(MyShaders* sh,
                     glm::vec3 pos, glm::vec3 scale, float rotY,
                     glm::vec3 color, Texture* tex,
                     float alpha, float specStr, float shine)
{
    glm::mat4 m = glm::translate(glm::mat4(1.f), pos);
    if (rotY != 0.f) m = glm::rotate(m, glm::radians(rotY), glm::vec3(0,1,0));
    m = glm::scale(m, scale);

    sh->setMat4("model", m);
    sh->setVec3("objectColor", color);
    sh->setFloat("alpha", alpha);
    sh->setFloat("specularStr", specStr);
    sh->setFloat("shininess", shine);

    if (tex) {
        tex->bind(0);
        sh->setInt("useTexture", 1);
    } else {
        sh->setInt("useTexture", 0);
    }

    glBindVertexArray(cubeVAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// =========================================================
//  drawCar  —  OBJ model with per-material texture binding
//              Falls back to cubes if OBJ not loaded
// =========================================================
void Render::drawCar(MyShaders* sh,
                     glm::vec3 pos, bool isPlayer, float rotY,
                     glm::vec3 bodyColorTint, float alpha,
                     Texture* bodyTexOverride)
{
    // Use override texture if provided, else default by player/obstacle
    Texture* bodyTex = bodyTexOverride ? bodyTexOverride
                     : (isPlayer ? &texPlayerBody : &texObsBodies[0]);

    if (carModel.loaded) {
        glm::mat4 mm = glm::translate(glm::mat4(1.f), pos);
        mm = glm::rotate(mm, glm::radians(rotY), glm::vec3(0,1,0));
        sh->setMat4("model", mm);
        sh->setFloat("alpha", alpha);

        // Draw each material group with the right texture
        for (const auto& sm : carModel.subMeshes) {
            bool isGlass  = (sm.material == "glass");
            bool isWheel  = (sm.material == "wheel");
            bool isLight  = (sm.material == "headlight");

            if (isGlass) {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                sh->setInt  ("useTexture", 0);
                sh->setVec3 ("objectColor", glm::vec3(0.55f, 0.85f, 1.f));
                sh->setFloat("alpha",       0.42f);
                sh->setFloat("specularStr", 0.95f);
                sh->setFloat("shininess",   128.f);
            } else if (isWheel) {
                texWheel.bind(0);
                sh->setInt  ("useTexture", 1);
                sh->setFloat("alpha",       1.f);
                sh->setFloat("specularStr", 0.5f);
                sh->setFloat("shininess",   48.f);
                sh->setVec3 ("objectColor", glm::vec3(1,1,1));
            } else if (isLight) {
                sh->setInt  ("useTexture", 0);
                sh->setVec3 ("objectColor",
                              isPlayer ? glm::vec3(1.f,0.95f,0.55f)
                                       : glm::vec3(1.f,0.3f, 0.3f));
                sh->setFloat("alpha",       1.f);
                sh->setFloat("specularStr", 1.f);
                sh->setFloat("shininess",   200.f);
            } else {
                // body / roof — UV-mapped texture
                bodyTex->bind(0);
                sh->setInt  ("useTexture", 1);
                sh->setVec3 ("objectColor", bodyColorTint);
                sh->setFloat("alpha",       alpha);
                sh->setFloat("specularStr", 0.7f);
                sh->setFloat("shininess",   90.f);
            }

            glBindVertexArray(sm.VAO);
            glDrawArrays(GL_TRIANGLES, 0, sm.vertexCount);
            glBindVertexArray(0);

            if (isGlass) glDisable(GL_BLEND);
        }
    }
    else {
        // ---- CUBE FALLBACK ----
        float dir = rotY;
        drawBox(sh, pos + glm::vec3(0,.28f,0), glm::vec3(1.15f,.55f,2.2f),
                dir, bodyColorTint, bodyTex, alpha, 0.6f, 70.f);
        drawBox(sh, pos + glm::vec3(0,.72f,.1f), glm::vec3(.88f,.38f,1.15f),
                dir, bodyColorTint * 0.75f, bodyTex, alpha, 0.5f, 50.f);
        // Windshield
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        drawBox(sh, pos + glm::vec3(0,.62f,(isPlayer?.58f:-.58f)),
                glm::vec3(.85f,.3f,.07f), dir,
                glm::vec3(.5f,.85f,1.f), nullptr, 0.42f, 0.95f, 128.f);
        glDisable(GL_BLEND);
        // Wheels (4 corners)
        float wSides[2] = {-1.f, 1.f};
        float wZvals[2] = { .72f, -.72f};
        for (int si = 0; si < 2; si++)
            for (int zi = 0; zi < 2; zi++)
                drawBox(sh, pos + glm::vec3(wSides[si]*.65f, 0.f, wZvals[zi]),
                        glm::vec3(.24f,.34f,.34f), 0.f,
                        glm::vec3(.12f,.12f,.12f), &texWheel, 1.f, 0.4f, 40.f);
        // Headlights
        glm::vec3 pCol = isPlayer ? glm::vec3(1.f,.95f,.55f) : glm::vec3(1.f,.3f,.3f);
        float fz = isPlayer ? 1.12f : -1.12f;
        drawBox(sh, pos+glm::vec3( .38f,.22f,fz), glm::vec3(.24f,.15f,.07f), 0.f, pCol, nullptr, 1.f, 1.f, 200.f);
        drawBox(sh, pos+glm::vec3(-.38f,.22f,fz), glm::vec3(.24f,.15f,.07f), 0.f, pCol, nullptr, 1.f, 1.f, 200.f);
    }
}

// =========================================================
//  drawTree
// =========================================================
void Render::drawTree(MyShaders* sh, const Tree& t)
{
    glm::vec3 leafCols[3] = {
        {0.12f,0.52f,0.08f}, {0.08f,0.40f,0.06f}, {0.50f,0.26f,0.04f}
    };
    glm::vec3 leaf = leafCols[t.colorIdx % 3];
    drawBox(sh, glm::vec3(t.x,.5f,t.z), glm::vec3(.28f,1.f,.28f), 0.f,
            glm::vec3(.42f,.25f,.10f), nullptr, 1.f, .08f, 12.f);
    drawBox(sh, glm::vec3(t.x,t.h,      t.z), glm::vec3(1.4f,1.f,1.4f),    0.f, leaf,       &texGrass, 1.f, .04f, 6.f);
    drawBox(sh, glm::vec3(t.x,t.h+.7f,  t.z), glm::vec3(1.f,.75f,1.f),     0.f, leaf*.9f,   &texGrass, 1.f, .04f, 6.f);
    drawBox(sh, glm::vec3(t.x,t.h+1.3f, t.z), glm::vec3(.6f,.6f,.6f),      0.f, leaf*.78f,  &texGrass, 1.f, .04f, 6.f);
}

// =========================================================
//  drawScene  —  main render call
// =========================================================
void Render::drawScene(const GameLogic& game, float scrW, float scrH)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // ---- Camera ----
    glm::vec3 camPos(game.playerX * 0.25f, 5.2f, 5.8f);
    glm::vec3 camTgt(game.playerX * 0.08f, 0.f, -6.f);
    glm::mat4 view = glm::lookAt(camPos, camTgt, glm::vec3(0,1,0));
    glm::mat4 proj = glm::perspective(glm::radians(58.f), scrW/scrH, 0.1f, 120.f);

    // ---- Sky background (no depth write) ----
    glDepthMask(GL_FALSE);
    skyShader->use();
    glBindVertexArray(skyVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    glDepthMask(GL_TRUE);

    // ---- Main shader setup ----
    objShader->use();
    objShader->setMat4 ("projection", proj);
    objShader->setMat4 ("view",       view);
    objShader->setVec3 ("lightDir",   lightDir);
    objShader->setVec3 ("lightColor", lightColor);
    objShader->setVec3 ("viewPos",    camPos);
    objShader->setVec3 ("fogColor",   fogColor);
    objShader->setFloat("ambientStr", 0.38f);
    objShader->setFloat("fogNear",    18.f);
    objShader->setFloat("fogFar",     42.f);
    objShader->setInt  ("tex",        0);

    float roadHW  = NUM_LANES * LANE_WIDTH * 0.5f;
    float roadLen = std::abs(ROAD_FAR - ROAD_NEAR);
    float midZ    = (ROAD_NEAR + ROAD_FAR) * 0.5f;

    // ---- Grass ----
    drawBox(objShader, glm::vec3(0,-.12f,midZ),
            glm::vec3(44.f,.12f,roadLen), 0.f,
            glm::vec3(1,1,1), &texGrass, 1.f, .02f, 4.f);

    // ---- Road (scrolling tiles) ----
    float seg  = 5.f;
    int   nSeg = (int)(roadLen / seg) + 3;
    float offZ = game.roadOff * seg;
    for (int i = 0; i < nSeg; i++) {
        float sz = ROAD_FAR - seg + i * seg + offZ;
        drawBox(objShader, glm::vec3(0,-.04f, sz + seg*.5f),
                glm::vec3(roadHW*2.f,.04f,seg-.03f), 0.f,
                glm::vec3(1,1,1), &texRoad, 1.f, .05f, 8.f);
    }

    // ---- Sidewalks ----
    drawBox(objShader, glm::vec3(-(roadHW+.5f), 0.f, midZ),
            glm::vec3(1.f,.12f,roadLen), 0.f,
            glm::vec3(1,1,1), &texSidewalk, 1.f, .1f, 16.f);
    drawBox(objShader, glm::vec3( (roadHW+.5f), 0.f, midZ),
            glm::vec3(1.f,.12f,roadLen), 0.f,
            glm::vec3(1,1,1), &texSidewalk, 1.f, .1f, 16.f);

    // ---- Trees ----
    for (const auto& t : game.trees)
        drawTree(objShader, t);

    // ---- Obstacles (each color uses its own PNG texture) ----
    for (const auto& o : game.obstacles) {
        float ox = game.laneX(o.lane);
        glm::vec3 tint = game.obsBodyColors[o.colorIdx];
        // Use one of the 4 preloaded colored textures
        int texIdx = o.colorIdx % 4;
        drawCar(objShader, glm::vec3(ox,0.f,o.z), false, 180.f, tint, 1.f,
                &texObsBodies[texIdx]);
    }

    // ---- Player car (blinks when invincible) ----
    bool showPlayer = !game.invincible || ((int)(game.invTimer * 8)) % 2 == 0;
    if (showPlayer)
        drawCar(objShader, glm::vec3(game.playerX,0.f,0.f), true, 0.f,
                glm::vec3(1,1,1), 1.f);

    // ---- Dark overlay for menu / pause / game over ----
    if (game.state != GS_RUNNING) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glm::mat4 ortho = glm::ortho(-1.f,1.f,-1.f,1.f);
        glm::mat4 id    = glm::mat4(1.f);
        objShader->setMat4 ("projection", ortho);
        objShader->setMat4 ("view",       id);
        glm::mat4 mm = glm::scale(glm::mat4(1.f), glm::vec3(2.f,2.f,.01f));
        objShader->setMat4 ("model",       mm);
        objShader->setVec3 ("objectColor", glm::vec3(.03f,.03f,.03f));
        objShader->setInt  ("useTexture",  0);
        objShader->setFloat("alpha",       0.60f);
        objShader->setFloat("specularStr", 0.f);
        objShader->setFloat("ambientStr",  1.f);
        glBindVertexArray(cubeVAO);
        glDrawElements(GL_TRIANGLES,36,GL_UNSIGNED_INT,0);
        glBindVertexArray(0);
        glDisable(GL_BLEND);
    }
}
