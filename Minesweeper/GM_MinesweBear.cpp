#include "GM_MinesweBear.hpp"
#include <iostream>
#include <raylib.h>
#include <vector>
#include <random>
#include <raylib.h>
#include <algorithm>
#include "HUD_MinesweBear.hpp"

GM_MinesweBear::GM_MinesweBear(GameInstance* game)
{
	_HUD = new HUD_MinesweBear(this);

	gameInstance = game;

	const float w = 200, h = 50;
	float gridBottom = GridOrigin().y + GridHeight();

	restartButton = Button({ 100, gridBottom - h, w, h }, "Restart", [this]() { SetUpGrid();});
	inputText = InputTextBox({ 100, gridBottom - h - 50, w, h }, "", "Enter Name");
}

void GM_MinesweBear::SetUpGrid()
{
	leftClicked = 0;
	rightClicked = 0;
	wastedChords = 0;
	usefulChords = 0;
	isTimerRunning = false;
	timer = 0.0f;
	numFlags = numFlags;

	gameState = GameState::Playing;
	grid.clear();


	for (int i = 0; i < gridSizeY; i++)
	{
		std::vector<MinesweBearCell> row;

		for (int j = 0; j < gridSizeX; j++)
		{
			row.push_back(MinesweBearCell(false, false, 0));
		}

		grid.push_back(row);
	}
}

void GM_MinesweBear::Update()
{

	if (nullptr != _HUD) {
		_HUD->Update();
	}

	if (isPaused) return;
	if (unPause) {
		unPause = false;
		return;
	}
	if (isTimerRunning) 
	{
		timer += GetFrameTime();
	}

	if (gameState != GameState::Playing)
	{
		isTimerRunning = false;
	}

	//It cannot be get key pressed due to the fact that the Hut has one and it seems to get rid of it.So it has to be is key press.

	if (IsKeyPressed(KEY_O)) 
	{
		for (int i = 0; i < gridSizeY; i++)
		{
			for (int j = 0; j < gridSizeX; j++)
			{
				if (grid[i][j].isMine)
				{
					grid[i][j].mark = CellMark::Flag;
				}
			}
		}
	}
	inputText.Update();
	restartButton.Update();

	if (gameState == GameState::Playing)
	{
		Vector2 mousePos = GetMousePosition();

		if (mousePos.x < GridOrigin().x || mousePos.y < GridOrigin().y) return;

		int col = (int)((mousePos.x - GridOrigin().x) / cellSize);
		int row = (int)((mousePos.y - GridOrigin().y) / cellSize);

		if (row >= gridSizeY || col >= gridSizeX) return;

		MinesweBearCell& cell = grid[row][col];

		bool chordGesture =
			(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) ||
			(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) ||
			IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE);

		if (chordGesture)
		{
			bool isRevealed = 0;

			if (cell.adjacentMines != 0)
			{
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

				int CountFlags = 0;

				for (int i = 0; i < numNeighbors; i++)
				{
					int neighborRow = row + neighborOffsets[i][0];
					int neighborCol = col + neighborOffsets[i][1];

					if (neighborRow < 0 || neighborRow >= gridSizeY || neighborCol < 0 || neighborCol >= gridSizeX) continue;
					if (grid[neighborRow][neighborCol].mark == CellMark::Flag)
					{
						CountFlags++;
					}
				}

				if (CountFlags == cell.adjacentMines)
				{
					for (int i = 0; i < numNeighbors; i++)
					{
						int neighborRow = row + neighborOffsets[i][0];
						int neighborCol = col + neighborOffsets[i][1];

						if (neighborRow < 0 || neighborRow >= gridSizeY || neighborCol < 0 || neighborCol >= gridSizeX) continue;

						MinesweBearCell& checkIsRevealedCell = grid[neighborRow][neighborCol];

						if (!checkIsRevealedCell.isRevealed && (checkIsRevealedCell.mark == CellMark::None || checkIsRevealedCell.mark == CellMark::Question))
						{
							OnClickCell(neighborRow, neighborCol);
							isRevealed = 1;                     
							if (gameState != GameState::Playing) break;
						}

					}

					if (isRevealed)
					{
						usefulChords++;
					}
					else
					{
						wastedChords++;
					}
				}

			}

		}
		else
		{
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && cell.mark == CellMark::None)
			{
				OnClickCell(row, col);
				leftClicked++;
			}

			if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !cell.isRevealed)
			{
				if (cell.mark == CellMark::None)
				{
					cell.mark = CellMark::Flag;
				}
				else if (cell.mark == CellMark::Flag)
				{
					cell.mark = CellMark::Question;
				}
				else
				{
					cell.mark = CellMark::None;
				}

				numFlags = 0;
				for (int i = 0; i < gridSizeY; i++)
				{
					for (int j = 0; j < gridSizeX; j++)
					{
						if (grid[i][j].mark == CellMark::Flag) {
							numFlags++;
						}
					}
				}

				rightClicked++;
			}
		}
	
	}

	if (gameState == GameState::GameOver)
	{
		//SetUpGrid();
	}

	if (gameState == GameState::Won)
	{
		//SetUpGrid();
	}

}

Vector2 GM_MinesweBear::GridOrigin() const
{
	return { (GetScreenWidth() - GridWidth()) / 2.0f,
			 (GetScreenHeight() - GridHeight()) / 2.0f };
}

void GM_MinesweBear::Draw() const
{

	const int statX = 100;
	const int statY = GridOrigin().y;	
	const int statFont = 30;
	const int lineGap = 40;

	DrawText("Statistics", statX, statY, statFont, BLACK);
	DrawText(TextFormat("Time: %.2f", timer), statX, statY + lineGap * 1, statFont, BLACK);
	DrawText(TextFormat("Mines left: %d", numMines - numFlags), statX, statY + lineGap * 2, statFont, BLACK);
	DrawText(TextFormat("Left clicks: %d", leftClicked), statX, statY + lineGap * 3, statFont, BLACK);
	DrawText(TextFormat("Right clicks: %d", rightClicked), statX, statY + lineGap * 4, statFont, BLACK);
	DrawText(TextFormat("Useful chords: %d", usefulChords), statX, statY + lineGap * 5, statFont, BLACK);
	DrawText(TextFormat("Wasted chords: %d", wastedChords), statX, statY + lineGap * 6, statFont, BLACK);

	restartButton.Draw();
	inputText.Draw();

	int fontSize = 60;

	if (gameState == GameState::GameOver)
	{
		const char* msg = "Game Over";
		int textW = MeasureText(msg, fontSize);
		DrawText(msg, (GetScreenWidth() - textW) / 2, 15, fontSize, RED);
	}

	if (gameState == GameState::Won)
	{
		const char* msg = "Game Won";
		int textW = MeasureText(msg, fontSize);
		DrawText(msg, (GetScreenWidth() - textW) / 2, 15, fontSize, GREEN);
	}

	Vector2 origin = GridOrigin();
	for (int i = 0; i < gridSizeY; i++)
	{
		for (int j = 0; j < gridSizeX; j++)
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

			if (grid[i][j].mark == CellMark::Flag) 
			{
				DrawCircle(x + cellSize / 2, y + cellSize / 2, cellSize / 2, BLUE);
			}

			if (grid[i][j].mark == CellMark::Question)
			{
				DrawCircle(x + cellSize / 2, y + cellSize / 2, cellSize / 2, BLACK);
			}

			if (!grid[i][j].isHighlight) 
			{
				DrawRectangleLines(x, y, cellSize, cellSize, BLACK);

			}
			else
			{
				DrawRectangleLines(x, y, cellSize, cellSize, GOLD);
			}
		}
	}

	if (nullptr != _HUD) {
		_HUD->Draw();
	}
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
	return row < gridSizeY && col < gridSizeX	;
}


void GM_MinesweBear::FloodFill(int row, int col) 
{
	if (row < 0 || row >= gridSizeY || col < 0 || col >= gridSizeX) return;

	MinesweBearCell& cell = grid[row][col];

	if (cell.isRevealed || cell.mark == CellMark::Flag) 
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

	if (cell.mark == CellMark::Question)
	{
		cell.mark = CellMark::None;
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
		int neighborRow = row + neighborOffsets[i][0];
		int neighborCol = col + neighborOffsets[i][1];

		if (neighborRow < 0 || neighborRow >= gridSizeY || neighborCol < 0 || neighborCol >= gridSizeX) continue;

		FloodFill(neighborRow, neighborCol);
	}
}

void GM_MinesweBear::OnClickCell(int row, int col)
{
	if (gameState != GameState::Playing)
	{
		return;
	}

	if (leftClicked == 0)
	{
		AddMines(numMines, row, col);
		isTimerRunning = true;
	}

	FloodFill(row, col);

	MinesweBearCell& cell = grid[row][col];


	cell.isRevealed = true;


	if (cell.isMine)
	{
		gameState = GameState::GameOver;

		cell.isHighlight = true;

		if (cell.isMine)
		{
			for (int i = 0; i < gridSizeY; i++)
			{
				for (int j = 0; j < gridSizeX; j++)
				{
					if (grid[i][j].mark == CellMark::Flag && !grid[i][j].isMine)
					{
						grid[i][j].isHighlight = true;

					}			
				}
			}
		}

		for (int i = 0; i < gridSizeY; i++)
		{
			for (int j = 0; j < gridSizeX; j++)
			{
				if (grid[i][j].isMine)
				{
					grid[i][j].isRevealed = 1;
				}
			}
		}
		return;
	}

	for (int i = 0; i < gridSizeY; i++)
	{
		for (int j = 0; j < gridSizeX; j++)
		{
			if (!grid[i][j].isRevealed && !grid[i][j].isMine)
			{
				gameState = GameState::Playing;
				return;
			}
		}
	}

	gameState = GameState::Won;

	for (int i = 0; i < gridSizeY; i++)
	{
		for (int j = 0; j < gridSizeX; j++)
		{
			if (grid[i][j].isMine)
			{
				grid[i][j].mark = CellMark::Flag;
				grid[i][j].isRevealed = 1;

			}
		}
	}
}

void GM_MinesweBear::AddMines(int numMines , int row , int col) 
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distribX(0, gridSizeY - 1);
	std::uniform_int_distribution<> distribY(0, gridSizeX - 1);

	int placed = 0;
	while (placed < numMines)
	{
		int mineRow = distribX(gen);
		int mineCol = distribY(gen);

		if (!grid[mineRow][mineCol].isMine && (mineRow != row || mineCol != col))
		{

			grid[mineRow][mineCol].isMine = true;
			placed++;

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
				int neighborRow = mineRow + neighborOffsets[i][0];
				int neighborCol = mineCol + neighborOffsets[i][1];

				if (neighborRow < 0 || neighborRow >= gridSizeY ||
					neighborCol < 0 || neighborCol >= gridSizeX) continue;

				grid[neighborRow][neighborCol].adjacentMines++;
			}
		}
	}

}

GameInstance* GM_MinesweBear::GetGameInstance()
{
	return gameInstance;
}	


void GM_MinesweBear::SetDifficulty(int sizeX, int sizeY, int numMines)
{
	gridSizeY = sizeY;
	gridSizeX = sizeX;  
	this->numMines = numMines;

	const int maxW = GetScreenWidth() - 2 * 420;   
	const int maxH = GetScreenHeight() - 180;      
	cellSize = std::min(maxW / gridSizeX, maxH / gridSizeY);

	SetUpGrid();
}
