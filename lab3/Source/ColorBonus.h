#pragma once
#include "Bonus.h"
class ColorBonus : public BasicBonus
{
public:
	ColorBonus();
	virtual std::set<int> apply(int pos, Board& board) override;
};

