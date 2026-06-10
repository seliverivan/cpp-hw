// BonusBlock.h
#pragma once
#include "Block.h"
class BonusBlock : public Block {
public:
    BonusBlock(double x, double y, double w, double h, BonusType bonus);
    void getColor(float& r, float& g, float& b) const override;
    bool onHit(Ball& ball) override;
    bool hasBonus() const override;
};