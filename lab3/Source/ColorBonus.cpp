#include "ColorBonus.h"
#include "Board.h"
#include "MyRand.h"

ColorBonus::ColorBonus() : BasicBonus(Bonus::ColorChanger) {}

std::set<int> ColorBonus::apply(int pos, Board& board){
    std::set<int> targets;
    auto& field = board.getField();
    int size = board.getSize();
    Color origColor = field[pos].getColor();
    int r0 = board.getRow(pos);
    int c0 = board.getCol(pos);

    std::vector<int> radiusCells;
    for (int dr = -3; dr <= 3; ++dr) {
        for (int dc = -3; dc <= 3; ++dc) {
            int nr = r0 + dr;
            int nc = c0 + dc;
            if (nr < 0 || nr >= size || nc < 0 || nc >= size) continue;
            int idx = board.fromCordToPos(nr, nc);
            if (idx == pos) continue;
            radiusCells.push_back(idx);
        }
    }

    std::shuffle(radiusCells.begin(), radiusCells.end(), MyRand::gener);
    if (radiusCells.empty()) return targets;

    auto it = std::find_if(radiusCells.begin(), radiusCells.end(),
        [&](int idx) { return field[idx].getColor() != Color::Empty; });
    if (it == radiusCells.end()) return targets;

    int targetPos = *it;
    field[targetPos].setColor(origColor);

    int changed = 0;
    for (size_t j = 0; j < radiusCells.size() && changed < 2; ++j) {
        int candPos = radiusCells[j];
        if (candPos == targetPos) continue;
        if (!board.areNeighbors(targetPos, candPos) && field[candPos].getColor() != Color::Empty) {
            field[candPos].setColor(origColor);
            ++changed;
        }
    }
    return targets;
}