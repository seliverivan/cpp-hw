#pragma once
#include "Bonus.h"

class BombBonus : public BasicBonus {
public:
    BombBonus();

    std::set<int> apply(int pos, Board& board) override;
};

