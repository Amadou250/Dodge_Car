#pragma once
#include <glm/glm.hpp>
#include <vector>

static const int   NUM_LANES   = 3;
static const float LANE_WIDTH  = 2.0f;
static const float ROAD_FAR    = -38.0f;
static const float ROAD_NEAR   =  3.0f;
static const float BASE_SPEED  =  7.0f;

enum GameState { GS_MENU, GS_RUNNING, GS_PAUSED, GS_GAMEOVER };

struct Obstacle {
    float z;
    int   lane;
    int   colorIdx;   // which obstacle color/texture to use
    bool  dead;
    bool  dodged;     // true once the obstacle passes behind the player (score point)
};

struct Tree {
    float x, z, h;
    int   colorIdx;
};

class GameLogic
{
public:
    GameState state    = GS_MENU;
    int       score    = 0;
    int       lives    = 3;
    float     timer    = 0.f;
    float     spawnInt = 2.f;
    float     roadOff  = 0.f;   // [0,1) UV scroll offset
    float     speed    = BASE_SPEED;

    int   playerLane = 1;
    float playerX    = 0.f;
    float targetX    = 0.f;
    bool  invincible = false;
    float invTimer   = 0.f;

    std::vector<Obstacle> obstacles;
    std::vector<Tree>     trees;

    // Obstacle car body colors
    glm::vec3 obsBodyColors[6] = {
        {0.85f,0.15f,0.10f}, {0.85f,0.50f,0.00f},
        {0.25f,0.10f,0.65f}, {0.08f,0.45f,0.10f},
        {0.68f,0.68f,0.06f}, {0.60f,0.18f,0.50f}
    };

    float laneX(int l) const { return (l - 1) * LANE_WIDTH; }

    void reset();
    void update(float dt, bool kLeft, bool kRight,
                bool kLeftPrev, bool kRightPrev);
    void generateTrees();
    void spawnObstacle();
};
