#include "Lvl_MinesweBear.hpp"
#include "GM_MinesweBear.hpp"

Lvl_MinesweBear::Lvl_MinesweBear(GameInstance* gameInstance, int sizeX, int sizeY, int numMines)
{
	_GameMode = new GM_MinesweBear(gameInstance);
	dynamic_cast<GM_MinesweBear*>(_GameMode)->SetDifficulty(sizeX, sizeY, numMines);
}

void Lvl_MinesweBear::Update()
{
	_GameMode->Update();
}

void Lvl_MinesweBear::Draw() const
{
	_GameMode->Draw();
}