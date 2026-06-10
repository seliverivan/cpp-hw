#define _USE_MATH_DEFINES
#include <iostream>
#include <GLFW/glfw3.h>
#include "Constants.h"
#include "Model.h"

void drawRect(const Rect& r, float red, float green, float blue, bool outline = true) {
    glColor3f(red, green, blue);
    glBegin(GL_QUADS);
    glVertex2d(r.getX(), r.getY());
    glVertex2d(r.getX() + r.getWidth(), r.getY());
    glVertex2d(r.getX() + r.getWidth(), r.getY() + r.getHeight());
    glVertex2d(r.getX(), r.getY() + r.getHeight());
    glEnd();

    if (outline) {
        glColor3f(0, 0, 0);
        glLineWidth(1.5f);
        glBegin(GL_LINE_LOOP);
        glVertex2d(r.getX(), r.getY());
        glVertex2d(r.getX() + r.getWidth(), r.getY());
        glVertex2d(r.getX() + r.getWidth(), r.getY() + r.getHeight());
        glVertex2d(r.getX(), r.getY() + r.getHeight());
        glEnd();
    }
}

void drawCircle(double cx, double cy, double r, float red, float green, float blue, bool outline = true) {
    glColor3f(red, green, blue);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(cx, cy);  // центр
    for (int i = 0; i <= CIRCLE_SEGMENTS; ++i) {
        double angle = 2 * M_PI * i / 32;
        double x = cx + cos(angle) * r;
        double y = cy + sin(angle) * r;
        glVertex2d(x, y);
    }
    glEnd();

    if (outline) {
        glColor3f(0, 0, 0);
        glLineWidth(1.5f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i <= 32; ++i) {
            double angle = 2 * M_PI * i / 32;
            double x = cx + cos(angle) * r;
            double y = cy + sin(angle) * r;
            glVertex2d(x, y);
        }
        glEnd();
    }
}

int main() {

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    int difficulty = 2;
    std::cout << "Choose difficulty (1 - Easy, 2 - Normal, 3 - Hard): ";
    std::cin >> difficulty;
    if (difficulty < 1 || difficulty > 3) {
        difficulty = 2;
    }
    Model model(800, 600, difficulty);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Arkanoid", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glViewport(0, 0, 800, 600);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 800, 600, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    std::cout << "Blocks count: " << model.getBlocks().size() << std::endl;

    double lastTime = glfwGetTime();
    bool spaceWasPressed = false;

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        double dt = now - lastTime;
        lastTime = now;
        if (dt > MAX_DT) {
            dt = MAX_DT;
        }

        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
            model.movePlatformLeft(dt);
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
            model.movePlatformRight(dt);

        bool spacePressed = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
        if (spacePressed && !spaceWasPressed) {
            model.launchBall();
            std::cout << "Space pressed - launching ball" << std::endl;
        }
        spaceWasPressed = spacePressed;

        model.update(dt);
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        for (const auto& b : model.getBlocks()) {
            float red, green, blue;
            b->getColor(red, green, blue);
            drawRect(b->getRect(), red, green, blue, true);
        }

        drawRect(model.getPlatform().getRect(), 0.3f, 0.9f, 0.3f, true);

        
        Vec2 ballPos = model.getBall().getPos();
        double radius = model.getBall().getRadius();
        if (radius < MIN_DRAW_RADIUS) {
            radius = DEFAULT_DRAW_RADIUS;
        }
        drawCircle(ballPos.getX(), ballPos.getY(), radius, 1.0f, 1.0f, 0.2f, true);

        for (const auto& bonusPtr : model.getBonuses()) {
            if (bonusPtr) {
                drawRect(bonusPtr->getRect(), 1.0f, 0.2f, 0.6f, true);
            }
        }

        glColor3f(1, 1, 1);
        glBegin(GL_LINE_LOOP);
        glVertex2d(0, 0); glVertex2d(WINDOW_WIDTH, 0); glVertex2d(WINDOW_WIDTH, WINDOW_HEIGHT); glVertex2d(0, WINDOW_HEIGHT);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}