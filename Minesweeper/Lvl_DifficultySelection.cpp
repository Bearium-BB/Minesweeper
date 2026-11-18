#include "Lvl_DifficultySelection.hpp"
#include "GM_DifficultySelection.hpp"
#include <iostream>

Lvl_DifficultySelection::Lvl_DifficultySelection(GameInstance* gameInstance)
{
	_GameMode = new GM_DifficultySelection(gameInstance);
}

void Lvl_DifficultySelection::Update()
{
	_GameMode->Update();
}

void Lvl_DifficultySelection::Draw() const
{
	_GameMode->Draw();
}