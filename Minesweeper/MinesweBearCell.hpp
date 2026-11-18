#pragma once

enum class CellMark { None, Flag, Question };

struct MinesweBearCell
{
	MinesweBearCell() = default;
	MinesweBearCell(bool mine, bool revealed, int adjacentMines);
	~MinesweBearCell() = default;
	bool isMine = false;
	bool isRevealed = false;
	CellMark mark = CellMark::None;	
	int adjacentMines = 0;
	bool isHighlight = false;
};

