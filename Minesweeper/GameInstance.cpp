#include "Lvl_MainMenu.hpp"
#include "Lvl_MinesweBear.hpp"
#include "Lvl_DifficultySelection.hpp"

#include "GameInstance.hpp"

GameInstance::GameInstance()
{
	currentLevel = 0;
	levels[0] = new Lvl_MainMenu(this);
	levels[1] = new Lvl_DifficultySelection(this);
	levels[2] = new Lvl_MinesweBear(this, 32, 32, 99);

}

GameInstance::~GameInstance()
{

}

void GameInstance::Update()
{
	levels[currentLevel]->Update();
}

void GameInstance::Draw()
{
	levels[currentLevel]->Draw();
}

void GameInstance::SetCurrentLevel(int level)
{
	currentLevel = level;
}

void GameInstance::SetDifficulty(int sizeX, int sizeY, int numMines)
{
	dynamic_cast<Lvl_MinesweBear*>(levels[2])->~Lvl_MinesweBear();
	levels[2] = new Lvl_MinesweBear(this, sizeX, sizeY, numMines);
}