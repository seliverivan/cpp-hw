#include "BombBonus.h"
#include "Myrand.h"
#include "Board.h"

BombBonus::BombBonus() : BasicBonus(Bonus::Bomb) {}

std::set<int> BombBonus::apply(int pos, Board& board){
    std::set<int> targets;
    int size = board.getSize();
    std::vector<int> all;
    all.reserve(size * size);
    for (int i = 0; i < size * size; ++i) {
        all.push_back(i);
    }
    std::shuffle(all.begin(), all.end(), MyRand::gener);
    int count = std::min(5, static_cast<int>(all.size()));
    for (int i = 0; i < count; ++i) {
        targets.insert(all[i]);
    }
    return targets;
}
