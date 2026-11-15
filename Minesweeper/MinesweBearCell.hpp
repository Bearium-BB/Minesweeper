#pragma once


struct MinesweBearCell
{
	MinesweBearCell() = default;
	MinesweBearCell(bool mine, bool revealed, bool flagged, int adjacentMines);
	~MinesweBearCell() = default;
	bool isMine = false;
	bool isRevealed = false;
	bool isFlagged = false;
	int adjacentMines = 0;
	bool isHighlight = false;
};
