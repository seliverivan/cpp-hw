#pragma once
#include "ColorEnum.h"
#include "BonusEnum.h"

class Gem {
private:
	Color color;
	Bonus bonus;

public:

	Gem();

	Gem(Color col);

	Gem(Color col, Bonus bon);

	void setColor(Color col);

	void setBonus(Bonus bon);

	Color getColor();

	Bonus getBonus();

	~Gem() = default;
};