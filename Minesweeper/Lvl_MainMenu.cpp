#include "Lvl_MainMenu.hpp"
#include "GM_MainMenu.hpp"

Lvl_MainMenu::Lvl_MainMenu(GameInstance* gameInstance)
{
	_GameMode = new GM_MainMenu(gameInstance);
}

void Lvl_MainMenu::Update()
{
	_GameMode->Update();
}

void Lvl_MainMenu::Draw() const
{
	_GameMode->Draw();
}