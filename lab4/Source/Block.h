#pragma once
#include "Rect.h"
#include "Ball.h"
#include "BonusType.h"

class Block {
protected:
    Rect rect;
    bool destroyed;
    BonusType bonusType;
public:

    Block(double x, double y, double w, double h, BonusType bonus = BonusType::NoBonus);

    virtual ~Block() = default;

    virtual bool onHit(Ball& ball) = 0;

    bool isDestroyed() const;
    const Rect& getRect() const;

    virtual bool hasBonus() const;

    Vec2 getCenter() const;
    BonusType getBonusType() const;

    virtual void getColor(float& r, float& g, float& b) const = 0;
    virtual bool isDestructible() const;
};