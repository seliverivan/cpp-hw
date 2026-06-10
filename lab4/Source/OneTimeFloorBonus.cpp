#include "OneTimeFloorBonus.h"
#include "Model.h"
#include "Constants.h"

OneTimeFloorBonus::OneTimeFloorBonus(const Vec2& center)
    : FallingBonus(center, BonusType::OneTimeFloor) {}

void OneTimeFloorBonus::activate(Model& model) {
    model.setOneTimeFloorAvailable(true);
}
