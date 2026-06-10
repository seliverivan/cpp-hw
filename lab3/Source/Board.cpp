#include "Board.h"
#include "MyRand.h"
#include "BombBonus.h"
#include "ColorBonus.h"
#include <memory>
#include<queue>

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

const Gem& Board::getGem(int pos) const {
	return field[pos];
};

int Board::getRow(int pos) const {
	return pos / size;
};

int Board::getCol(int pos) const {
	return pos % size;
};

std::vector<Gem>& Board::getField() {
	return field;
}

int Board::fromCordToPos(int row, int col) const {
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
					field[newIdx] = std::move(field[idx]);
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
			Color newColor = Color(colordistrib(MyRand::gener));
			std::unique_ptr<BasicBonus> newBonus = nullptr;
			if (chancedistrib(MyRand::gener) <= 5) {
				Bonus bonType = Bonus(bonusdistrib(MyRand::gener));
				switch (bonType) {
				case Bonus::Bomb:
					newBonus = std::make_unique<BombBonus>();
					break;
				case Bonus::ColorChanger:
					newBonus = std::make_unique<ColorBonus>();
					break;
				default:
					break;
				}
			}
			gem = Gem(newColor, std::move(newBonus));
		}
	}
};

bool Board::areNeighbors(int p1, int p2) const {
	int rowSel = getRow(p1);
	int colSel = getCol(p1);
	int row = getRow(p2);
	int col = getCol(p2);
	return abs(rowSel - row) + abs(colSel - col) == 1;
}

std::set<int> Board::activateBonus(int pos) {
	BasicBonus* bonus = field[pos].getBonus();
	if (bonus) {
		return bonus->apply(pos, *this);
	}
	return {};
}

std::set<int> Board::findCoords() {
	std::set<int> positions;
	std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));

	for (int row = 0; row < size; ++row) {
		for (int col = 0; col < size; ++col) {
			int startPos = fromCordToPos(row, col);
			Color curColor = field[startPos].getColor();
			if (curColor == Color::Empty || visited[row][col]) continue;

			std::queue<std::pair<int, int>> q;
			q.push({ row, col });
			visited[row][col] = true;
			std::vector<int> component;

			while (!q.empty()) {
				int r = q.front().first;
				int c = q.front().second;
				q.pop();
				int p = fromCordToPos(r, c);
				component.push_back(p);

				const int dr[] = { 1, -1, 0, 0 };
				const int dc[] = { 0, 0, 1, -1 };
				for (int d = 0; d < 4; ++d) {
					int nr = r + dr[d];
					int nc = c + dc[d];
					if (nr >= 0 && nr < size && nc >= 0 && nc < size) {
						int npos = fromCordToPos(nr, nc);
						if (!visited[nr][nc] && field[npos].getColor() == curColor) {
							visited[nr][nc] = true;
							q.push({ nr, nc });
						}
					}
				}
			}

			if (component.size() >= 3) {
				positions.insert(component.begin(), component.end());
			}
		}
	}
	return positions;
}

void Board::deleteGems(const std::set<int>& positions) {

	std::set<int> toDelete = positions;

	for (auto it = toDelete.begin(); it != toDelete.end(); ++it) {

		int pos = *it;
		if (field[pos].getColor() == Color::Empty) {
			continue;
		}

		if (field[pos].hasBonus()) {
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
		if (areNeighbors(selectedPos, pos)) {
			trySwap(pos);
			return;
		}
		else {
			selectedPos = pos;
			return;
		}
	}
};