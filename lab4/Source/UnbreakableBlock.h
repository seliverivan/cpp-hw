
#pragma once
#include "Block.h"
class UnbreakableBlock : public Block {
public:
    UnbreakableBlock(double x, double y, double w, double h);
    bool isDestructible() const override;
    void getColor(float& r, float& g, float& b) const override;
    bool onHit(Ball& ball) override;
};