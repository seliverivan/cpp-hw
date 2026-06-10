#include "PlatformSizeDownBonus.h"
#include "Model.h"
#include "Constants.h"

PlatformSizeDownBonus::PlatformSizeDownBonus(const Vec2& center)
    : FallingBonus(center, BonusType::PlatformSizeDown) {}

void PlatformSizeDownBonus::activate(Model& model) {
    Platform& platform = model.getPlatform();
    double newWidth = platform.getRect().getWidth() * PLATFORM_SIZE_DOWN_FACTOR;
    platform.resize(newWidth);
}