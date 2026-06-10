#include "BonusFactory.h"
#include "PlatformSizeUpBonus.h"
#include "PlatformSizeDownBonus.h"
#include "BallSpeedUpBonus.h"
#include "BallSpeedDownBonus.h"
#include "StickyBonus.h"
#include "OneTimeFloorBonus.h"
#include "RandomTrajectoryBonus.h"

std::unique_ptr<FallingBonus> BonusFactory::createBonus(BonusType type, const Vec2& center) {
    switch (type) {
    case BonusType::PlatformSizeUp:   return std::make_unique<PlatformSizeUpBonus>(center);
    case BonusType::PlatformSizeDown: return std::make_unique<PlatformSizeDownBonus>(center);
    case BonusType::BallSpeedUp:      return std::make_unique<BallSpeedUpBonus>(center);
    case BonusType::BallSpeedDown:    return std::make_unique<BallSpeedDownBonus>(center);
    case BonusType::Sticky:           return std::make_unique<StickyBonus>(center);
    case BonusType::OneTimeFloor:     return std::make_unique<OneTimeFloorBonus>(center);
    case BonusType::RandomTrajectory: return std::make_unique<RandomTrajectoryBonus>(center);
    default:                          return nullptr;
    }
}