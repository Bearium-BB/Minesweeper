#include "MinesweBearCell.hpp"

MinesweBearCell::MinesweBearCell(bool mine, bool revealed, bool flagged, int adjacentMines) 
{
	isMine = mine;
	isRevealed = revealed;
	isFlagged = flagged;
	adjacentMines = adjacentMines;
}