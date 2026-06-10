#pragma once
#include "Rect.h"
#include "BonusType.h"

class Model;

class FallingBonus {
private:
    Rect rect;
    BonusType type;
    double fallSpeed;
    bool active;
public:
    FallingBonus(const Vec2& center, BonusType t, double size = 20.0, double speed = 150.0);
    void update(double dt);
    const Rect& getRect() const;
    BonusType getType() const;
    bool isActive() const;
    void deactivate();

    virtual void activate(Model& model) = 0;
};