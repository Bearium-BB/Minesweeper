#include "GM_MainMenu.hpp"
#include "HUD.hpp"
#include <iostream>

GM_MainMenu::GM_MainMenu(GameInstance* game)
{
	gameInstance = game;
	buttonStart = Button({ 100, 100, 200, 50 }, "Start", [this]() { gameInstance->SetCurrentLevel(1); });
	buttonEnd = Button({ 100, 175, 200, 50 }, "End", []() { std::cout << "End button clicked!" << std::endl; });

}

void GM_MainMenu::Update()
{
	if (nullptr != _HUD) {
		_HUD->Update();
	}
	buttonStart.Update();
	buttonEnd.Update();

}

void GM_MainMenu::Draw() const
{
	if (nullptr != _HUD) {
		_HUD->Draw();
	}
	buttonStart.Draw();
	buttonEnd.Draw();

}