#include "HUD_MinesweBear.hpp"
#include "GlobalState.hpp"

HUD_MinesweBear::HUD_MinesweBear(GM_MinesweBear* _gameMode)
{
	gameMode = _gameMode;

	const float w = 400, h = 80;
	const float x = (GetScreenWidth() - w) / 2.0f;   

	continueButton = Button({ x, 480, w, h }, "Continue", [this]() { gameMode->isPaused = false; }, 40);

	exitButton = Button({ x, 580, w, h }, "Exit", []() { GlobalState::isRunning = false; }, 40);
}

void HUD_MinesweBear::Update()
{
	if (GetKeyPressed() == KEY_ESCAPE)
	{
		gameMode->isPaused = !gameMode->isPaused;

		if (gameMode->isPaused)
		{
			gameMode->unPause = true;
		}
	}

	if (gameMode->isPaused)
	{
		continueButton.Update();
		exitButton.Update();
	}

}

void HUD_MinesweBear::Draw() const
{
    if (!gameMode->isPaused) return;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));

    const int boxW = 600, boxH = 360;
    const int boxX = (GetScreenWidth() - boxW) / 2;   
    const int boxY = (GetScreenHeight() - boxH) / 2;     

    DrawRectangle(boxX, boxY, boxW, boxH, RAYWHITE);
	DrawRectangleLines(boxX, boxY, boxW, boxH, BLACK);

    const char* title = "Paused";
    const int titleSize = 60;
    int titleW = MeasureText(title, titleSize);
    DrawText(title, (GetScreenWidth() - titleW) / 2, boxY + 25, titleSize, BLACK);

    continueButton.Draw();
    exitButton.Draw();
}