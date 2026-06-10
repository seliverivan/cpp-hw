#pragma once
#include "vector"
#include "set"
#include "Gem.h"
class Board
{
private:
	int size;
	std::vector<Gem> field; 
	int selectedPos;

	void moveGems();

	void fillBoard();

	std::set<int> activateBonus(int GemPos);

	void deleteGems(const std::set<int>& positions);

	std::set<int> findCoords();

	void changeBoard();

	bool trySwap(int posOfSenond);

public:
	
	Board(int n);

	Board(Board&&) = default;

	Board& operator=(Board&&) = default;

	Board(const Board&) = delete;

	Board& operator=(const Board&) = delete;

	int fromCordToPos(int row, int col) const;

	bool areNeighbors(int p1, int p2) const;

	int getSize() const;

	int getSelected() const;

	const Gem& getGem(int pos) const;

	void setSize(int n);

	void selectCell(int pos);

	int getRow(int pos) const;

	int getCol(int pos) const;

	std::vector<Gem>& getField();

	~Board() = default;
};

