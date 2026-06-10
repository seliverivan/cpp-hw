#include "PlatformSizeUpBonus.h"
#include "Model.h"
#include "Constants.h"

PlatformSizeUpBonus::PlatformSizeUpBonus(const Vec2& center)
    : FallingBonus(center, BonusType::PlatformSizeUp) {}

void PlatformSizeUpBonus::activate(Model& model) {
    Platform& platform = model.getPlatform();
    double newWidth = platform.getRect().getWidth() * PLATFORM_SIZE_UP_FACTOR;
    platform.resize(newWidth);
}