#include "Lvl_MinesweBear.hpp"
#include "GM_MinesweBear.hpp"

Lvl_MinesweBear::Lvl_MinesweBear(GameInstance* gameInstance)
{
	_GameMode = new GM_MinesweBear(gameInstance);
}

void Lvl_MinesweBear::Update()
{
	_GameMode->Update();
}

void Lvl_MinesweBear::Draw() const
{
	_GameMode->Draw();
}