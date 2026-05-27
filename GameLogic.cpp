#include "GameLogic.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>

// Points awarded each time player successfully dodges an obstacle
static const int POINTS_PER_DODGE = 10;

void GameLogic::generateTrees()
{
    trees.clear();
    float roadHW = NUM_LANES * LANE_WIDTH * 0.5f;
    for (int i = 0; i < 24; i++) {
        Tree t;
        float side = (rand() % 2 == 0) ? -1.f : 1.f;
        t.x = side * (roadHW + 0.8f + (float)(rand() % 3));
        t.z = ROAD_FAR + (float)(rand() % (int)(ROAD_NEAR - ROAD_FAR));
        t.h = 1.4f + (float)(rand() % 3) * 0.45f;
        t.colorIdx = rand() % 3;
        trees.push_back(t);
    }
}

void GameLogic::spawnObstacle()
{
    Obstacle o;
    o.z        = ROAD_FAR + 2.f;
    o.lane     = rand() % NUM_LANES;
    o.colorIdx = rand() % 6;
    o.dead     = false;
    o.dodged   = false;   // not yet passed the player
    obstacles.push_back(o);
}

void GameLogic::reset()
{
    state      = GS_RUNNING;
    score      = 0;
    lives      = 3;
    timer      = 0.f;
    spawnInt   = 2.f;
    roadOff    = 0.f;
    speed      = BASE_SPEED;
    playerLane = 1;
    playerX    = 0.f;
    targetX    = 0.f;
    invincible = false;
    invTimer   = 0.f;
    obstacles.clear();
    generateTrees();
}

void GameLogic::update(float dt, bool kLeft, bool kRight,
                        bool kLeftPrev, bool kRightPrev)
{
    if (state != GS_RUNNING) return;

    // Speed increases every 5 dodged obstacles
    speed = std::min(BASE_SPEED + (float)(score / 5) * 0.4f, 24.f);

    // Road UV scroll (visual only, not tied to score)
    roadOff += speed * dt * 0.12f;
    if (roadOff > 1.f) roadOff -= 1.f;

    // Lane change (edge-triggered: one press = one lane)
    if ( kLeft && !kLeftPrev  && playerLane > 0)           playerLane--;
    if (kRight && !kRightPrev && playerLane < NUM_LANES-1) playerLane++;

    // Smooth lateral interpolation
    targetX = laneX(playerLane);
    playerX += (targetX - playerX) * dt * 14.f;

    // Invincibility frames countdown
    if (invincible) {
        invTimer -= dt;
        if (invTimer <= 0.f) invincible = false;
    }

    // Obstacle spawn — interval decreases with score
    timer   += dt;
    spawnInt = std::max(0.5f, 2.f - (float)score * 0.04f);
    if (timer >= spawnInt) {
        timer = 0.f;
        spawnObstacle();
    }

    // Move obstacles + collision + dodge detection
    for (auto& o : obstacles) {
        o.z += speed * dt;

        // --- Collision check ---
        if (!o.dead && !invincible) {
            float ox = laneX(o.lane);
            if (std::abs(ox - playerX) < 0.95f && std::abs(o.z) < 1.9f) {
                o.dead     = true;
                lives--;
                invincible = true;
                invTimer   = 1.6f;
                if (lives <= 0) state = GS_GAMEOVER;
            }
        }

        // --- Dodge check: obstacle passed the player without hitting ---
        // obstacle.z > ROAD_NEAR means it went past the camera (behind player)
        if (!o.dead && !o.dodged && o.z > ROAD_NEAR) {
            o.dodged = true;
            score   += POINTS_PER_DODGE;   // +10 points per avoided obstacle
        }
    }

    // Remove off-screen or dead obstacles
    obstacles.erase(
        std::remove_if(obstacles.begin(), obstacles.end(),
            [](const Obstacle& o){ return o.z > ROAD_NEAR + 5.f || o.dead; }),
        obstacles.end());

    // Recycle trees (infinite scroll)
    for (auto& t : trees) {
        t.z += speed * dt * 0.45f;
        if (t.z > ROAD_NEAR + 6.f) {
            t.z = ROAD_FAR - (float)(rand() % 6);
            t.colorIdx = rand() % 3;
        }
    }
}
