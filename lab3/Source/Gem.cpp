#include "Gem.h"

Gem::Gem() {
	color = Color::Empty;
	bonus = Bonus::NoBonus;
}

Gem::Gem(Color col) {
	color = Color(col);
	bonus = Bonus(Bonus::NoBonus);
};

Gem::Gem(Color col, Bonus bon){
	color = Color(col);
	bonus = Bonus(bon);
};

void Gem::setColor(Color col) {
	color = col;
};

void Gem::setBonus(Bonus bon) {
	bonus = bon;
};

Color Gem::getColor() {
	return color;
};

Bonus Gem::getBonus() {
	return bonus;
};