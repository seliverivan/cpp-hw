#pragma once
#include "BonusEnum.h"
#include <set>

class Board;

class BasicBonus {
private:
    Bonus bonType = Bonus::NoBonus;
public:
    BasicBonus() = default;
    BasicBonus(Bonus b);

    Bonus getType() const;
    void setType(Bonus b);

    virtual std::set<int> apply(int pos, Board& board) = 0;
    virtual ~BasicBonus() = default;
};