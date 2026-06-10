#pragma once
#include "ColorEnum.h"
#include "Bonus.h"
#include <memory>

class Gem {
private:
	Color color;
	std::unique_ptr<BasicBonus> bonus;

public:

	Gem();

	Gem(Color col);

	Gem(Gem&& other);

	Gem& operator=(Gem&& other);

	Gem(const Gem&) = delete;

	Gem& operator=(const Gem&) = delete;

	Gem(Color col, std::unique_ptr<BasicBonus> bon);

	void setColor(Color col);

	void setBonus(std::unique_ptr<BasicBonus> bon);

	Color getColor() const;

	BasicBonus* getBonus() const;

	bool hasBonus() const;

	~Gem() = default;
};