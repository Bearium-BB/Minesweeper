#pragma once
#include "GameMode.hpp"
#include "GameInstance.hpp"
#include <vector>
#include "MinesweBearCell.hpp"
#include <raylib.h>
#include "Button.hpp"
#include "InputTextBox.hpp"

enum class GameState
{
	Playing,
	Won,
	GameOver
};

class GM_MinesweBear : public GameMode
{
	public:
		GM_MinesweBear();
		GM_MinesweBear(GameInstance* game);
		~GM_MinesweBear() = default;
		void Update();
		void Draw() const;
		void SetDifficulty(int sizeX ,int sizeY, int numMines);
		bool isPaused = false;
		bool unPause = false;
		GameInstance* GetGameInstance();

	private:
		int leftClicked = 0;
		int rightClicked = 0;
		float timer = 0.0f;
		bool isTimerRunning = false;
		int numMines = 40;
		int numFlags = 0;
		int gridSizeX = 9;
		int gridSizeY = 9;
		int usefulChords = 0;
		int wastedChords = 0;

		GameState gameState = GameState::Playing;

		int cellSize = 100;

		int GridWidth() const { return gridSizeX * cellSize; }
		int GridHeight() const { return gridSizeY * cellSize; }

		Vector2 GridOrigin() const;

		bool CellAt(Vector2 pos, int& row, int& col) const;

		void FloodFill(int row, int col);

		void OnClickCell(int row, int col);

		void SetUpGrid();

		void AddMines(int numMines , int row , int col);

		Button restartButton;

		std::vector<std::vector<MinesweBearCell>> grid;

		InputTextBox inputText;


};
