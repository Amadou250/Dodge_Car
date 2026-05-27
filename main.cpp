

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <sstream>

#include "MyShaders.h"
#include "Texture.h"
#include "ObjLoader.h"
#include "GameLogic.h"
#include "Render.h"

static const int SCR_W = 900;
static const int SCR_H = 650;

// ---- Input state ----
static bool kLeft  = false, kRight = false;
static bool pkLeft = false, pkRight = false;
static GameLogic game;

// =========================================================
//  GLFW CALLBACKS
// =========================================================
static void keyCB(GLFWwindow* win, int key, int /*sc*/, int action, int /*mods*/)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(win, true);

    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_SPACE || key == GLFW_KEY_ENTER) {
            if      (game.state == GS_RUNNING)  game.state = GS_PAUSED;
            else if (game.state == GS_PAUSED)   game.state = GS_RUNNING;
            else                                game.reset();
        }
        if (key == GLFW_KEY_R && game.state == GS_GAMEOVER)
            game.reset();
    }

    kLeft  = glfwGetKey(win, GLFW_KEY_LEFT)  == GLFW_PRESS
          || glfwGetKey(win, GLFW_KEY_A)      == GLFW_PRESS;
    kRight = glfwGetKey(win, GLFW_KEY_RIGHT)  == GLFW_PRESS
          || glfwGetKey(win, GLFW_KEY_D)      == GLFW_PRESS;
}

static void fbCB(GLFWwindow*, int w, int h) { glViewport(0, 0, w, h); }

// =========================================================
//  HUD: displayed in window title bar
// =========================================================
static void updateTitle(GLFWwindow* win)
{
    std::ostringstream ss;
    switch (game.state) {
    case GS_MENU:
        ss << "DODGE CARS  |  Press ENTER to play  |  A/D or Arrow keys to steer";
        break;
    case GS_PAUSED:
        ss << "[PAUSED]  Score: " << game.score
           << "   Lives: " << game.lives << "   |   SPACE to resume";
        break;
    case GS_GAMEOVER:
        ss << "GAME OVER!   Final score: " << game.score
           << "   |   R or SPACE to restart";
        break;
    default: {
        int dodges = game.score / 10;  // each dodge = 10 pts
        ss << "Score: " << game.score
           << "  (+" << dodges << " dodges)"
           << "   Lives: " << game.lives
           << "   Speed: x" << (int)(game.speed * 10 / (int)BASE_SPEED) / 10
           << "." << (int)(game.speed * 10 / (int)BASE_SPEED) % 10;
        break;
    }
    }
    glfwSetWindowTitle(win, ss.str().c_str());
}

// =========================================================
//  MAIN
// =========================================================
int main()
{
    // ---- GLFW init ----
    if (!glfwInit()) { std::cerr << "[main] GLFW init failed\n"; return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* win = glfwCreateWindow(SCR_W, SCR_H,
        "DODGE CARS  |  Press ENTER to play", nullptr, nullptr);
    if (!win) { std::cerr << "[main] Window creation failed\n"; glfwTerminate(); return -1; }

    glfwMakeContextCurrent(win);
    glfwSetKeyCallback(win, keyCB);
    glfwSetFramebufferSizeCallback(win, fbCB);
    glfwSwapInterval(1); // VSync

    // ---- GLAD ----
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "[main] GLAD init failed\n"; return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glClearColor(0.52f, 0.74f, 0.91f, 1.f);

    // ---- Render system ----
    Render renderer;
    if (!renderer.init(SCR_W, SCR_H)) {
        std::cerr << "[main] Render init failed\n";
        glfwTerminate(); return -1;
    }

    // ---- Game init ----
    game.generateTrees();

    float lastTime = (float)glfwGetTime();

    // =========================================================
    //  MAIN LOOP
    // =========================================================
    while (!glfwWindowShouldClose(win)) {
        float now = (float)glfwGetTime();
        float dt  = now - lastTime;
        lastTime  = now;
        if (dt > 0.05f) dt = 0.05f; // cap delta to avoid spiral of death

        glfwPollEvents();
        updateTitle(win);

        // Update game logic
        game.update(dt, kLeft, kRight, pkLeft, pkRight);
        pkLeft  = kLeft;
        pkRight = kRight;

        // Render scene
        int fbW, fbH;
        glfwGetFramebufferSize(win, &fbW, &fbH);
        glViewport(0, 0, fbW, fbH);
        renderer.drawScene(game, (float)fbW, (float)fbH);

        glfwSwapBuffers(win);
    }

    glfwTerminate();
    return 0;
}
