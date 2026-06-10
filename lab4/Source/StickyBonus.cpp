#include "StickyBonus.h"
#include "Model.h"
#include "Constants.h"

StickyBonus::StickyBonus(const Vec2& center)
    : FallingBonus(center, BonusType::Sticky) {}

void StickyBonus::activate(Model& model) {
    model.getBall().setSticky(true);
}