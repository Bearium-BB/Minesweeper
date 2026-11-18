#include "GM_MainMenu.hpp"
#include "HUD.hpp"
#include <iostream>
#include "GlobalState.hpp"

GM_MainMenu::GM_MainMenu(GameInstance* game)
{
	gameInstance = game;

	const float w = 400, h = 100;
	const float x = (GetScreenWidth() - w) / 2.0f; 

	buttonStart = Button({ x, 300, w, h }, "Start", [this]() { gameInstance->SetCurrentLevel(1); }, 50);
	buttonEnd = Button({ x, 450, w, h }, "End", []() { GlobalState::isRunning = false; }, 50);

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

	const char* title = "MinesweBear";
	const int titleSize = 100;
	int titleW = MeasureText(title, titleSize);

	DrawText(title, (GetScreenWidth() - titleW) / 2, 100, titleSize, BLACK);

}