#define _USE_MATH_DEFINES

#include "Model.h"
#include "UnbreakableBlock.h"
#include "SpeedUpBlock.h"
#include "HealthBlock.h"
#include "BonusBlock.h"
#include "FallingBonus.h"
#include "MyRand.h"
#include "BonusFactory.h"
#include "Constants.h"
#include <algorithm>
#include <iostream>

Model::Model(double w, double h, int difficulty)
    : width(w), height(h), ball(), platform(w / 2 - PLATFORM_OFFSET_X_FROM_CENTER, h - PLATFORM_OFFSET_Y_FROM_BOTTOM, PLATFORM_INIT_WIDTH, PLATFORM_INIT_HEIGHT, PLATFORM_INIT_SPEED), score(0), misses(0), gameOver(false),
    oneTimeFloorAvailable(false), randomTrajTimer(-1.0)
{
    Vec2 stickCenter(platform.getRect().getX() + platform.getRect().getWidth() / 2, 0);
    ball.stickTo(stickCenter, platform.getRect().getY());
    createLevel(difficulty);
}

void Model::createLevel(int difficulty) {
    int rows, cols;
    switch (difficulty) {
    case 1: rows = EASY_ROWS; cols = EASY_COLS; break;   // легкий Ц 18 блоков
    case 2: rows = NORMAL_ROWS; cols = NORMAL_COLS; break;   // средний Ц 40 блоков
    case 3: rows = HARD_ROWS; cols = HARD_COLS; break;  // сложный Ц 70 блоков
    default: rows = NORMAL_ROWS; cols = NORMAL_COLS;
    }
    double brickW = width / (cols + 1);
    double brickH = BLOCK_HEIGHT;
    double startX = (width - cols * brickW) / 2;
    double startY = BLOCKS_START_Y;
    int bonusCount = static_cast<int>(BonusType::BonusCount);
    std::uniform_int_distribution<> bonusdistrib(0, bonusCount - 1);

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {

            double x = startX + col * brickW;
            double y = startY + row * brickH;

            if (row == 0) {
                // Ќеразрушаемые
                blocks.push_back(std::make_unique<UnbreakableBlock>(x, y, brickW, brickH));
            }
            else if (row == 1 && col % 3 == 0) {
                // SpeedUp блок + случайный бонус
                BonusType bonus = static_cast<BonusType>(bonusdistrib(MyRand::gener));
                blocks.push_back(std::make_unique<SpeedUpBlock>(x, y, brickW, brickH, bonus));
            }
            else if (row == 2 && col % 4 == 0) {
                // Health блок (2 здоровь€) + бонус
                BonusType bonus = static_cast<BonusType>(bonusdistrib(MyRand::gener));
                blocks.push_back(std::make_unique<HealthBlock>(x, y, brickW, brickH, 2, bonus));
            }
            else if (row == 3 && col % 2 == 0) {
                // ќбычный блок с бонусом
                BonusType bonus = static_cast<BonusType>(bonusdistrib(MyRand::gener));
                blocks.push_back(std::make_unique<BonusBlock>(x, y, brickW, brickH, bonus));
            }
            else {
                // ќбычный блок без бонуса
                blocks.push_back(std::make_unique<BonusBlock>(x, y, brickW, brickH, BonusType::NoBonus));
            }
        }
    }
}

void Model::movePlatformLeft(double dt) {
    if (!gameOver) {
        platform.moveLeft(dt);
    }
}

void Model::movePlatformRight(double dt) {
    if (!gameOver) {
        platform.moveRight(dt);
    }
}

void Model::launchBall() {
    if (ball.isSticky()) {
        ball.launch(BALL_DEFAULT_LAUNCH_VEL);
        ball.setSticky(false);
    }
}

void Model::resetBallToPlatform() {
    ball.setSticky(true); 
    ball.setActive(true);
    ball.setVel(Vec2(0, 0));
    Vec2 stickCenter(platform.getRect().getX() + platform.getRect().getWidth() / 2, 0);
    ball.stickTo(stickCenter, platform.getRect().getY());
}

void Model::spawnBonus(const Vec2& pos, BonusType type) {
    auto bonus = BonusFactory::createBonus(type, pos);
    if (bonus) {
        bonuses.push_back(std::move(bonus));
    }
}

void Model::updateBonuses(double dt) {

    for (auto& bonus : bonuses) {
        bonus->update(dt);
    }
    auto it = bonuses.begin();
    while (it != bonuses.end()) {
        if (!(*it)->isActive() || (*it)->getRect().getY() > height) {
            it = bonuses.erase(it);
        }
        else {
            ++it;
        }
    }
}

void Model::checkBonusesCollision() {
    const Rect& platformRect = platform.getRect();
    for (auto& bonus : bonuses) {
        if (!bonus->isActive()) {
            continue;
        }
        if (platformRect.intersects(bonus->getRect())) {
            bonus->activate(*this);
            bonus->deactivate();
        }
    }
}

void Model::checkBallWallCollision() {
    double r = ball.getRadius();
    Vec2 pos = ball.getPos();
    Vec2 vel = ball.getVel();

    if (pos.getX() - r < 0) {
        ball.setPos(Vec2(r, pos.getY()));
        ball.setVel(Vec2(-vel.getX(), vel.getY()));
    }
    else if (pos.getX() + r > width) {
        ball.setPos(Vec2(width - r, pos.getY()));
        ball.setVel(Vec2(-vel.getX(), vel.getY()));
    }

    if (pos.getY() - r < 0) {
        ball.setPos(Vec2(pos.getX(), r));
        ball.setVel(Vec2(vel.getX(), -vel.getY()));
    }
}

void Model::checkBallPlatformCollision() {
    const Rect& pad = platform.getRect();
    double r = ball.getRadius();
    Vec2 ballPos = ball.getPos();

    double closestX = std::max(pad.getX(), std::min(ballPos.getX(), pad.getX() + pad.getWidth()));
    double closestY = std::max(pad.getY(), std::min(ballPos.getY(), pad.getY() + pad.getHeight()));
    double dx = ballPos.getX() - closestX;
    double dy = ballPos.getY() - closestY;
    double dist2 = dx * dx + dy * dy;

    if (dist2 < r * r) {
        Vec2 vel = ball.getVel();
        double hitPos = (ballPos.getX() - pad.getX()) / pad.getWidth();
        double angle = (hitPos - 0.5) * PLATFORM_ANGLE_FACTOR;
        double speed = vel.length();
        double newAngle = -M_PI / 2 + angle;

        Vec2 newVel(cos(newAngle) * speed, sin(newAngle) * speed);
        ball.setVel(newVel);

        double overlap = r - sqrt(dist2);
        Vec2 normal(0, -1);
        ball.setPos(ballPos + normal * overlap);
    }
}

void Model::checkBallBlockCollision() {
    double r = ball.getRadius();
    Vec2 ballPos = ball.getPos();
    for (auto& blockPtr : blocks) {
        if (blockPtr->isDestroyed()) {
            continue;
        }

        const Rect& rect = blockPtr->getRect();

        double closestX = std::max(rect.getX(), std::min(ballPos.getX(), rect.getX() + rect.getWidth()));
        double closestY = std::max(rect.getY(), std::min(ballPos.getY(), rect.getY() + rect.getHeight()));
        double dx = ballPos.getX() - closestX;
        double dy = ballPos.getY() - closestY;
        double dist2 = dx * dx + dy * dy;

        if (dist2 < r * r) {
            Vec2 normal;
            if (std::abs(dx) > std::abs(dy)) {
                normal = Vec2((dx > 0) ? 1 : -1, 0);
            }
            else {
                normal = Vec2(0, (dy > 0) ? 1 : -1);
            }

            Vec2 vel = ball.getVel();
            double dot = vel.getX() * normal.getX() + vel.getY() * normal.getY();
            if (dot < 0) {
                vel = vel - normal * (2 * dot);
                ball.setVel(vel);
            }
            
            double overlap = r - sqrt(dist2);
            ball.setPos(ballPos + normal * overlap);

            
            bool destroyed = blockPtr->onHit(ball);
            if (destroyed) {
                score++;
                if (blockPtr->hasBonus()) {
                    spawnBonus(blockPtr->getCenter(), blockPtr->getBonusType());
                }
            }
            break;
        }
    }
    blocks.erase(std::remove_if(blocks.begin(), blocks.end(),
        [](const std::unique_ptr<Block>& b) { return b->isDestroyed(); }),
        blocks.end());
}

void Model::update(double dt) {
    if (gameOver) return;

    if (ball.isSticky()) {
        Vec2 center(platform.getRect().getX() + platform.getRect().getWidth() / 2, 0);
        ball.stickTo(center, platform.getRect().getY());
        return;
    }

    //проверка учащена, дл€ избежани€ пролеотв сквозь
    const int SUBSTEPS = PHYSICS_SUBSTEPS;
    double subDt = dt / SUBSTEPS; 

    for (int i = 0; i < SUBSTEPS; ++i) {
        ball.update(subDt);              
        handleCollisions(subDt);         
    }

    if (ball.getPos().getY() + ball.getRadius() > height) {
        if (oneTimeFloorAvailable) {
            oneTimeFloorAvailable = false;
            ball.setPos(Vec2(ball.getPos().getX(), height - ball.getRadius()));
            ball.setVel(Vec2(ball.getVel().getX(), -std::abs(ball.getVel().getY())));
        }
        else {
            misses++;
            if (misses >= MAX_MISSES) {
                gameOver = true;
            }
            else {
                resetBallToPlatform();
            }
        }
    }


    if (randomTrajTimer > 0) {
        randomTrajTimer -= dt;           
        if (randomTrajTimer <= 0) {
            double speed = ball.getVel().length();
            if (speed < MIN_SPEED_FOR_RANDOM_TRAJ) speed = DEFAULT_SPEED_FOR_RANDOM_TRAJ;

            std::uniform_real_distribution<double> angleDegDist(MIN_ANGLE_IN_DISTRIB, MAX_ANGLE_IN_DISTRIB);
            double angleDeg = angleDegDist(MyRand::gener);
            if (std::uniform_int_distribution<>(0, 1)(MyRand::gener) == 0)
                angleDeg = -angleDeg;     // вверх

            double angleRad = angleDeg * M_PI / 180.0;
            ball.setVel(Vec2(sin(angleRad) * speed, -cos(angleRad) * speed));
            randomTrajTimer = -1.0;
        }
    }

    bool anyDestructibleLeft = false;
    for (const auto& b : blocks) {
        if (b->isDestructible()) {
            anyDestructibleLeft = true;
            break;
        }
    }
    if (!anyDestructibleLeft) {
        gameOver = true;
        std::cout << "You win! Final score: " << score << std::endl;
    }
}

void Model::handleCollisions(double dt) {
    checkBallWallCollision();
    checkBallPlatformCollision();
    checkBallBlockCollision();
    updateBonuses(dt);
    checkBonusesCollision();
}

const Ball& Model::getBall() const {
    return ball;
}

Ball& Model::getBall() {
    return ball; 
}

const Platform& Model::getPlatform() const {
    return platform;
}

Platform& Model::getPlatform() {
    return platform; 
}

const std::vector<std::unique_ptr<Block>>& Model::getBlocks() const {
    return blocks;
}

const std::vector<std::unique_ptr<FallingBonus>>& Model::getBonuses() const {
    return bonuses;
}

int Model::getScore() const {
    return score;
}

int Model::getMisses() const {
    return misses;
}

void Model::setOneTimeFloorAvailable(bool value) {
    oneTimeFloorAvailable = value;
}

void Model::setRandomTrajTimer(double seconds) {
    randomTrajTimer = seconds; 
}