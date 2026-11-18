#pragma once
#include "Level.hpp"
#include <map>

class GameInstance
{
	public:
		GameInstance();
		~GameInstance();
		void Update();
		void Draw();
		void SetCurrentLevel(int level);
		int GetCurrentLevel();
		void SetDifficulty(int sizeX, int sizeY, int numMines);
		
	private:
		int currentLevel;
		std::map<int, Level*> levels;
};
