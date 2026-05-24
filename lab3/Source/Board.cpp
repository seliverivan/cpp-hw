#include "Board.h"
#include "MyRand.h"

Board::Board(int n) : size(n), field(n* n) {
	selectedPos = -1;
	int colorCount = static_cast<int>(Color::Count) - 1;
	std::uniform_int_distribution<> colorDist(0, colorCount);

	for (int row = 0; row < size; ++row) {
		for (int col = 0; col < size; ++col) {
			std::set<Color> forbidden;

			if (col >= 2 && field[fromCordToPos(row, col - 1)].getColor() == field[fromCordToPos(row, col - 2)].getColor())
				forbidden.insert(field[fromCordToPos(row, col - 1)].getColor());

			if (row >= 2 && field[fromCordToPos(row - 1, col)].getColor() == field[fromCordToPos(row - 2, col)].getColor())
				forbidden.insert(field[fromCordToPos(row - 1, col)].getColor());

			Color color;
			do {
				color = Color(colorDist(MyRand::gener));
			} while (forbidden.count(color) > 0);
			field[fromCordToPos(row, col)] = Gem(color);
		}
	}
}

int Board::getSize() const {
	return size;
};

int Board::getSelected() const {
	return selectedPos;
};

Gem Board::getGem(int pos) const {
	return field[pos];
};

int Board::getRow(int pos) {
	return pos / size;
};

int Board::getCol(int pos) {
	return pos % size;
};

int Board::fromCordToPos(int row, int col) {
	return row * size + col;
};

void Board::setSize(int n) {
	size = n;
};

void Board::moveGems() {
	for (int col = 0; col < size; ++col) {
		int writeRow = size - 1;
		for (int row = size - 1; row >= 0; --row) {
			int idx = fromCordToPos(row, col);
			if (field[idx].getColor() != Color::Empty) {
				if (row != writeRow) {
					int newIdx = fromCordToPos(writeRow, col);
					field[newIdx] = field[idx];
					field[idx] = Gem(Color::Empty);
				}
				--writeRow;
			}
		}
	}
};

void Board::fillBoard() {
	int colorCount = static_cast<int>(Color::Count);
	int bonusCount = static_cast<int>(Bonus::Count);
	std::uniform_int_distribution<> colordistrib(0, colorCount - 1);
	std::uniform_int_distribution<> bonusdistrib(0, bonusCount - 1);
	std::uniform_int_distribution<> chancedistrib(0, 99);
	for (auto& gem : field) {
		if (gem.getColor() == Color::Empty) {
			Bonus bon = Bonus::NoBonus;
			if (chancedistrib(MyRand::gener) <= 5) {
				bon = Bonus(bonusdistrib(MyRand::gener));
			}
			gem = Gem(Color(colordistrib(MyRand::gener)), bon);
		}
	}
};

bool Board::checkGemMatch(int pos) {
	int row = getRow(pos);
	int col = getCol(pos);
	int verticalcount = 0;
	int horizontalcount = 0;

	int irow = row;
	int icol = col;
	Color originalColor = field[pos].getColor();
	if (originalColor == Color::Empty) {
		return false;
	}

	while (irow < size && field[fromCordToPos(irow, col)].getColor() == originalColor) {
		irow++;
		verticalcount++;
	}

	irow = row - 1;
	icol = col;
	while (irow >= 0 && field[fromCordToPos(irow, col)].getColor() == originalColor) {
		irow--;
		verticalcount++;
	}

	irow = row;
	icol = col;
	while (icol < size && field[fromCordToPos(row, icol)].getColor() == originalColor) {
		icol++;
		horizontalcount++;
	}

	irow = row;
	icol = col - 1;
	while (icol >= 0 && field[fromCordToPos(row, icol)].getColor() == originalColor) {
		icol--;
		horizontalcount++;
	}

	if (horizontalcount >= 3 || verticalcount >= 3) {
		return true;
	}
	else {
		return false;
	}
};

bool Board::areNeighbors(int p1, int p2) {
	int rowSel = getRow(p1);
	int colSel = getCol(p1);
	int row = getRow(p2);
	int col = getCol(p2);
	return abs(rowSel - row) + abs(colSel - col) == 1;
}

std::set<int> Board::activateBonus(int pos) {

	std::set<int> targets;
	Bonus b = field[pos].getBonus();

	if (b == Bonus::Bomb) {
		std::vector<int> all;
		for (int i = 0; i < size * size; ++i) {
			all.push_back(i);
		}
		std::shuffle(all.begin(), all.end(), MyRand::gener);
		for (int i = 0; i < 5 && i < static_cast<int>(all.size()); ++i) {
			targets.insert(all[i]);
		}
	}

	else if (b == Bonus::ColorChanger) {
		Color origColor = field[pos].getColor();
		int r0 = getRow(pos);
		int c0 = getCol(pos);

		std::vector<int> radiusCells;
		for (int deltarow = -3; deltarow <= 3; ++deltarow) {
			for (int deltacol = -3; deltacol <= 3; ++deltacol) {
				int newrow = r0 + deltarow;
				int newcol = c0 + deltacol;
				if (newrow < 0 || newrow >= size || newcol < 0 || newcol >= size) {
					continue;
				}
				int idx = fromCordToPos(newrow, newcol);
				if (idx == pos) {
					continue;
				}
				radiusCells.push_back(idx);
			}
		}

		std::shuffle(radiusCells.begin(), radiusCells.end(), MyRand::gener);
		if (!radiusCells.empty()) {
			int i = 0;
			while (i < radiusCells.size() && field[radiusCells[i]].getColor() == Color::Empty) {
				++i;
			}
			if (i == radiusCells.size()) {
				return targets;
			}
			int targetPos = radiusCells[i];
			field[targetPos].setColor(origColor);
				
			int changed = 0;
			for (int j = 1; j < static_cast<int>(radiusCells.size()) && changed < 2; ++j) {
				int candPos = radiusCells[j];
				if (!areNeighbors(targetPos, candPos) && field[candPos].getColor() != Color::Empty) {
					field[candPos].setColor(origColor);
					++changed;
				}
			}
		}
	}
	return targets;
}

std::set<int> Board::findCoords() {
	std::set<int> positions;
	for (int pos = 0; pos < size * size; pos++) {
		if (checkGemMatch(pos)) {
			positions.insert(pos);
		}
	}
	return positions;
};

void Board::deleteGems(const std::set<int>& positions) {

	std::set<int> toDelete = positions;

	for (auto it = toDelete.begin(); it != toDelete.end(); ++it) {

		int pos = *it;
		if (field[pos].getColor() == Color::Empty) {
			continue;
		}

		if (field[pos].getBonus() != Bonus::NoBonus) {
			auto newTargets = activateBonus(pos);
			for (int t : newTargets) {
				if (field[t].getColor() != Color::Empty) {
					toDelete.insert(t);
				}
			}
		}
		field[pos] = Gem(Color::Empty);
	}
}

void Board::changeBoard() {

	std::set<int> coords = findCoords();
	while (!coords.empty()) {
		deleteGems(coords);
		moveGems();
		fillBoard();
		coords = findCoords();
	}
}

bool Board::trySwap(int posOfSenond) {

	int pos1 = selectedPos;
	int pos2 = posOfSenond;

	std::swap(field[pos1], field[pos2]);

	std::set<int> coords = findCoords();
	if (!coords.empty()) {
		changeBoard();
		selectedPos = -1;
		return true;
	}
	else {
		std::swap(field[pos1], field[pos2]);
		selectedPos = -1;
		return false;
	}
}

void Board::selectCell(int pos) {
	
	if (field[pos].getColor() == Color::Empty) {
		selectedPos = -1;
		return;
	}

	if (selectedPos == -1) {
		selectedPos = pos;
		return;
	}
	else {
		if (selectedPos == pos) {
			selectedPos = -1;
			return;
		}
		if (areNeighbors(selectedPos,pos)) {
			trySwap(pos);
			return;
		}
		else {
			selectedPos = pos;
			return;
		}
	}
};


