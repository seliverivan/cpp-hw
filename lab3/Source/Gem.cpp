#include "Gem.h"

Gem::Gem() {
	color = Color::Empty;
	bonus = nullptr;
}

Gem::Gem(Color col) {
	color = Color(col);
	bonus = nullptr;
};

Gem::Gem(Color col, std::unique_ptr<BasicBonus> bon){
	color = Color(col);
	bonus = std::move(bon);
};

void Gem::setColor(Color col) {
	color = col;
};

void Gem::setBonus(std::unique_ptr<BasicBonus> bon) {
	bonus = std::move(bon);
};

Color Gem::getColor() const{
	return color;
};

BasicBonus* Gem::getBonus() const{
	return bonus.get();
};

bool Gem::hasBonus() const {
	return bonus != nullptr;
}

Gem::Gem(Gem&& other) {
	color = other.color;
	bonus = std::move(other.bonus);
}

Gem& Gem::operator=(Gem&& other){
	if (this != &other) {
		color = other.color;
		bonus = std::move(other.bonus);
	}
	return *this;
}