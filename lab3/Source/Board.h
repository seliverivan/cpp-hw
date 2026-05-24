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

	bool checkGemMatch(int pos);

	std::set<int> activateBonus(int GemPos);

	void deleteGems(const std::set<int>& positions);

	std::set<int> findCoords();

	void changeBoard();

	bool trySwap(int posOfSenond);

	int getRow(int pos);

	int getCol(int pos);

	int fromCordToPos(int row, int col);

	bool areNeighbors(int p1, int p2);

public:
	
	Board(int n);

	int getSize() const;

	int getSelected() const;

	Gem getGem(int pos) const;

	void setSize(int n);

	void selectCell(int pos);

	~Board() = default;
};

