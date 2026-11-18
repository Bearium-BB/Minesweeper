#include "MinesweBearCell.hpp"

MinesweBearCell::MinesweBearCell(bool mine, bool revealed, int adjacentMines) 
{
	isMine = mine;
	isRevealed = revealed;
	mark = CellMark::None;
	this->adjacentMines = adjacentMines;
}