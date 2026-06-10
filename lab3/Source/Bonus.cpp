#include "Bonus.h"


BasicBonus::BasicBonus(Bonus b) {
	bonType = b;
}

Bonus BasicBonus::getType() const {
	return bonType;
}

void BasicBonus::setType(Bonus b){
	bonType = b;
}