#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Board.h"

int g_windowSize = 600;
int g_cellSize = 75;
Board board(8);

void setColor(Color c) {
    switch (c) {
    case Color::Red:    glColor3ub(255, 80, 80);  break;
    case Color::Yellow: glColor3ub(255, 255, 100); break;
    case Color::Green:  glColor3ub(80, 230, 80);  break;
    case Color::Blue:   glColor3ub(80, 80, 255);  break;
    case Color::Purple: glColor3ub(200, 80, 255); break;
    default:            glColor3ub(200, 200, 200); break;
    }
}

void render(const Board& board) {
    glClear(GL_COLOR_BUFFER_BIT);

    int size = board.getSize();
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            int pos = r * size + c;
            const Gem& gem = board.getGem(pos);
            if (gem.getColor() == Color::Empty) continue;

            int x = c * g_cellSize;
            int y = r * g_cellSize;

            setColor(gem.getColor());
            glBegin(GL_QUADS);
            glVertex2i(x, y);
            glVertex2i(x + g_cellSize, y);
            glVertex2i(x + g_cellSize, y + g_cellSize);
            glVertex2i(x, y + g_cellSize);
            glEnd();

            if (gem.hasBonus()) {
                float cx = x + g_cellSize / 2.0f;
                float cy = y + g_cellSize / 2.0f;
                float r = g_cellSize * 0.25f;

                Bonus bonusType = gem.getBonus()->getType();

                switch (bonusType) {
                case Bonus::Bomb: {
                    glColor3f(0.1f, 0.1f, 0.1f);
                    glBegin(GL_TRIANGLE_FAN);
                    glVertex2f(cx, cy);
                    for (int i = 0; i <= 20; ++i) {
                        float angle = 2.0f * 3.14159f * i / 20;
                        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
                    }
                    glEnd();
                    glColor3f(1.0f, 0.5f, 0.0f);
                    glPointSize(6.0f);
                    glBegin(GL_POINTS);
                    glVertex2f(cx + r * 0.4f, cy + r * 0.4f);
                    glEnd();
                    break;
                }
                case Bonus::ColorChanger: {
                    glColor3f(0.2f, 0.4f, 1.0f);
                    glBegin(GL_TRIANGLE_FAN);
                    glVertex2f(cx, cy);
                    for (int i = 0; i <= 20; ++i) {
                        float angle = 2.0f * 3.14159f * i / 20;
                        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
                    }
                    glEnd();
                    glColor3f(1.0f, 1.0f, 1.0f);
                    glLineWidth(2.5f);
                    glBegin(GL_LINE_STRIP);
                    for (int i = 5; i <= 15; ++i) {
                        float angle = 2.0f * 3.14159f * i / 20;
                        glVertex2f(cx + r * 0.5f * cos(angle), cy + r * 0.5f * sin(angle));
                    }
                    glEnd();
                    break;
                }
                default: break;
                }
            }
        }
    }

    int sel = board.getSelected();
    if (sel != -1) {
        int r = sel / size;
        int c = sel % size;
        int x = c * g_cellSize;
        int y = r * g_cellSize;
        glColor3f(1.0f, 1.0f, 0.0f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2i(x, y);
        glVertex2i(x + g_cellSize, y);
        glVertex2i(x + g_cellSize, y + g_cellSize);
        glVertex2i(x, y + g_cellSize);
        glEnd();
    }
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double xpos;
        double ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        int col = static_cast<int>(xpos) / g_cellSize;
        int row = (g_windowSize - static_cast<int>(ypos)) / g_cellSize;

        int size = board.getSize();
        if (row >= 0 && row < size && col >= 0 && col < size) {
            int pos = row * size + col;
            board.selectCell(pos);
        }
    }
}

int main() {

    int boardSize = 8;
    std::cout << "Enter board size (5-15): ";
    std::cin >> boardSize;
    if (boardSize < 5) {
        boardSize = 5;
    }
    if (boardSize > 15) {
        boardSize = 15;
    }

    g_cellSize = 600 / boardSize;

    if (g_cellSize > 80) {
        g_cellSize = 80;
    }
    if (g_cellSize < 40) {
        g_cellSize = 40;
    }

    g_windowSize = g_cellSize * boardSize;

    board = Board(boardSize);

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(g_windowSize, g_windowSize, "GEMS", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, g_windowSize, g_windowSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, g_windowSize, 0, g_windowSize, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        render(board);
        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}