#pragma once
#include "Block.h"
class HealthBlock : public Block {
private:
    int health;
public:
    HealthBlock(double x, double y, double w, double h, int hp, BonusType bonus);
    void getColor(float& r, float& g, float& b) const override;
    bool onHit(Ball& ball) override;
    bool hasBonus() const override;
};