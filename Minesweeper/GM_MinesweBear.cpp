#include "GM_MinesweBear.hpp"
#include "HUD.hpp"
#include <iostream>
#include <raylib.h>
#include <vector>
#include <random>
#include <raylib.h>



GM_MinesweBear::GM_MinesweBear(GameInstance* game)
{
	gameInstance = game;
	for (int i = 0; i < 9; i++)
	{
		std::vector<MinesweBearCell> row;

		for (int j = 0; j < 9; j++)
		{
			row.push_back(MinesweBearCell(false, false, false,0));
		}

		grid.push_back(row);
	}

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distrib(0, 8);

	for (int i = 0; i < 10; ++i) {
		PlaceMine(distrib(gen), distrib(gen));
	}
}

void GM_MinesweBear::Update()
{
	if (nullptr != _HUD) {
		_HUD->Update();
	}

	Vector2 mousePos = GetMousePosition();

	if (mousePos.x < GridOrigin().x || mousePos.y < GridOrigin().y) return;

	int col = (int)((mousePos.x - GridOrigin().x) / cellSize);
	int row = (int)((mousePos.y - GridOrigin().y) / cellSize);

	if (row >= size || col >= size) return;      

	MinesweBearCell& cell = grid[row][col];

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !cell.isFlagged) 
	{
		FloodFill(row, col);
		cell.isRevealed = true;
	}

	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !cell.isRevealed)
		cell.isFlagged = !cell.isFlagged;
}

Vector2 GM_MinesweBear::GridOrigin() const
{
	return { (GetScreenWidth() - GridPixels()) / 2.0f, (GetScreenHeight() - GridPixels()) / 2.0f };

}

void GM_MinesweBear::Draw() const
{
	if (nullptr != _HUD) {
		_HUD->Draw();
	}
	
	Vector2 origin = GridOrigin();
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			int x = (int)origin.x + j * cellSize;
			int y = (int)origin.y + i * cellSize;

			if (!grid[i][j].isRevealed) {
				DrawRectangle(x, y, cellSize, cellSize, GRAY);
			}
			else if (grid[i][j].isMine)
			{
				DrawRectangle(x, y, cellSize, cellSize, RED);
			}

			if (grid[i][j].isRevealed)
			{
				if(grid[i][j].adjacentMines > 0 && !grid[i][j].isMine)
				{
					Color numColor = BLACK;

					switch (grid[i][j].adjacentMines)
					{
						case 1: numColor = { 70, 130, 230, 255 }; 
							  break;   
						case 2: numColor = { 0, 128, 0, 255 };    
							  break;   
						case 3: numColor = { 220, 0, 0, 255 };    
							  break;   
						case 4: numColor = { 0, 0, 139, 255 };    
							  break;   
						case 5: numColor = { 139, 69, 19, 255 };  
							  break;   
						case 6: numColor = { 0, 170, 170, 255 };  
							  break;   
						case 7: numColor = BLACK;                 
							break;   
						case 8: numColor = GRAY;                  
							break;   
					}

					const char* label = TextFormat("%d", grid[i][j].adjacentMines);
					int fontSize = 24;
					int textW = MeasureText(label, fontSize);
					DrawText(label,
						x + (cellSize - textW) / 2,
						y + (cellSize - fontSize) / 2,
						fontSize, numColor);
				}
			}
			if (grid[i][j].isFlagged) 
			{
				DrawRectangle(x, y, cellSize, cellSize, BLUE);
			}
			DrawRectangleLines(x, y, cellSize, cellSize, BLACK);
		}
	}
}

int GM_MinesweBear::GridPixels() const
{
	return size * cellSize; 
}

bool GM_MinesweBear::CellAt(Vector2 pos, int& row, int& col) const
{
	Vector2 origin = GridOrigin();
	if (pos.x < origin.x || pos.y < origin.y) 
	{
		return false;
	}

	col = (int)((pos.x - origin.x) / cellSize);
	row = (int)((pos.y - origin.y) / cellSize);
	return row < size && col < size;
}

void GM_MinesweBear::PlaceMine(int mineRow, int mineCol)
{
	grid[mineRow][mineCol].isMine = true;

	for (int rowOffset = -1; rowOffset <= 1; rowOffset++)
	{
		for (int colOffset = -1; colOffset <= 1; colOffset++)
		{
			if (rowOffset == 0 && colOffset == 0) 
			{
				continue;
			} 

			int neighborRow = mineRow + rowOffset;
			int neighborCol = mineCol + colOffset;

			if (neighborRow < 0 || neighborRow >= size || neighborCol < 0 || neighborCol >= size) 
			{
				continue;
			}

			grid[neighborRow][neighborCol].adjacentMines++;
		}
	}
}

void GM_MinesweBear::FloodFill(int row, int col) 
{
	if (row < 0 || row >= size || col < 0 || col >= size) return;

	MinesweBearCell& cell = grid[row][col];

	if (cell.isRevealed || cell.isFlagged) 
	{
		return;
	}

	cell.isRevealed = true;

	if (cell.isMine)

	{
		return;
	}

	if (cell.adjacentMines > 0) 
	{
		return;
	} 

	const int neighborOffsets[8][2] =
	{
		{-1, -1}, // Top Left
		{-1,  0}, // Top
		{-1,  1}, // Top Right
		{ 0, -1}, // Left
		{ 0,  1}, // Right
		{ 1, -1}, // Bottom Left
		{ 1,  0}, // Bottom
		{ 1,  1}  // Bottom Right
	};

	int numNeighbors = sizeof(neighborOffsets) / sizeof(neighborOffsets[0]);

	for (int i = 0; i < numNeighbors; i++)
	{
		FloodFill(row + neighborOffsets[i][0], col + neighborOffsets[i][1]);
	}
}

