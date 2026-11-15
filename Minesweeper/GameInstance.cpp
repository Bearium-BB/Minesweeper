#pragma once
#include "Lvl_MainMenu.hpp"
#include "Lvl_MinesweBear.hpp"
#include "GameInstance.hpp"

GameInstance::GameInstance()
{
	currentLevel = 0;
	levels[0] = new Lvl_MainMenu(this);
	levels[1] = new Lvl_MinesweBear(this);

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