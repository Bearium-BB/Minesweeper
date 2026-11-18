#include "GM_DifficultySelection.hpp"
#include "HUD.hpp"
#include <iostream>
#include "GlobalState.hpp"

GM_DifficultySelection::GM_DifficultySelection(GameInstance* game)
{
	gameInstance = game;

	const float w = 400, h = 100;
	const float x = (GetScreenWidth() - w) / 2.0f;

	buttonHard = Button({ x, 300, w, h }, "Hard", [this]() { gameInstance->SetDifficulty(30,16,99); gameInstance->SetCurrentLevel(2); }, 50);
	buttonMedium = Button({ x, 400, w, h }, "Medium", [this]() { gameInstance->SetDifficulty(16,16,40); gameInstance->SetCurrentLevel(2); }, 50);
	buttonEasy = Button({ x, 500, w, h }, "Easy", [this]() { gameInstance->SetDifficulty(9,9,10); gameInstance->SetCurrentLevel(2);}, 50);
	buttonBack = Button({ x, 600, w, h }, "Back", [this]() { gameInstance->SetCurrentLevel(0); }, 50);


}

void GM_DifficultySelection::Update()
{
	if (nullptr != _HUD) {
		_HUD->Update();
	}

	buttonHard.Update();
	buttonMedium.Update();
	buttonEasy.Update();
	buttonBack.Update();

}

void GM_DifficultySelection::Draw() const
{
	if (nullptr != _HUD) {
		_HUD->Draw();
	}
	buttonHard.Draw();
	buttonMedium.Draw();
	buttonEasy.Draw();
	buttonBack.Draw();

	const char* title = "Difficulty";
	const int titleSize = 100;
	int titleW = MeasureText(title, titleSize);

	DrawText(title, (GetScreenWidth() - titleW) / 2, 100, titleSize, BLACK);

}