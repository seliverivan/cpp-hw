#pragma once
#include "Block.h"
class SpeedUpBlock : public Block {
public:
    SpeedUpBlock(double x, double y, double w, double h, BonusType bonus);
    void getColor(float& r, float& g, float& b) const override;
    bool onHit(Ball& ball) override;
};
