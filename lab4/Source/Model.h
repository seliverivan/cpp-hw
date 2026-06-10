#pragma once
#include <vector>
#include <memory>
#include "Ball.h"
#include "Platform.h"
#include "Block.h"
#include "UnbreakableBlock.h"
#include "SpeedUpBlock.h"
#include "HealthBlock.h"
#include "BonusBlock.h"
#include "BonusType.h"  
#include "FallingBonus.h" 

class Model {
private:
    double width;
    double height;
    Ball ball;
    Platform platform;
    std::vector<std::unique_ptr<Block>> blocks;
    std::vector<std::unique_ptr<FallingBonus>> bonuses;

    int score;
    int misses;
    bool gameOver;
    bool oneTimeFloorAvailable;
    double randomTrajTimer;

public:
    Model(double w, double h, int difficulty = 2);
    void update(double dt);
    void movePlatformLeft(double dt);
    void movePlatformRight(double dt);
    void launchBall();
    void spawnBonus(const Vec2& pos, BonusType type);

    const Ball& getBall() const;
    const Platform& getPlatform() const;
    Ball& getBall();
    Platform& getPlatform();
    void setOneTimeFloorAvailable(bool value);
    void setRandomTrajTimer(double seconds);
    const std::vector<std::unique_ptr<Block>>& getBlocks() const;
    const std::vector<std::unique_ptr<FallingBonus>>& getBonuses() const;
    int getScore() const;
    int getMisses() const;
    bool isGameOver() const;

private:
    void handleCollisions(double dt);
    void checkBallWallCollision();
    void checkBallPlatformCollision();
    void checkBallBlockCollision();
    void checkBonusesCollision();
    void updateBonuses(double dt);
    void resetBallToPlatform();
    void createLevel(int difficulty);
};