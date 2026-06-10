#include "RandomTrajectoryBonus.h"
#include "MyRand.h"
#include "Model.h"
#include "Constants.h"

RandomTrajectoryBonus::RandomTrajectoryBonus(const Vec2& center)
    : FallingBonus(center, BonusType::RandomTrajectory) {}

void RandomTrajectoryBonus::activate(Model& model) {
    std::uniform_int_distribution<> dist(RANDOM_TRAJ_MIN_MS, RANDOM_TRAJ_MAX_MS);
    double seconds = dist(MyRand::gener) / 1000.0;
    model.setRandomTrajTimer(seconds);
}