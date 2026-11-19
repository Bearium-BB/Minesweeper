#include <iostream>
#include <raylib.h>
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif
#include "GameInstance.hpp"
#include "GlobalState.hpp"
#include <iostream>

#include "DatabaseLeaderboard.hpp"

GameInstance* gameInstance = nullptr;

void UpdateDrawFrame()
{
	gameInstance->Update();
	BeginDrawing();
		ClearBackground(RAYWHITE);
		gameInstance->Draw();
	EndDrawing();
}


int main()
{
    //std::cout << "Hello World!\n";


	const int screenWidth = 1920;
	const int screenHeight = 1080;

	SetTraceLogLevel(LOG_NONE);

	InitWindow(screenWidth, screenHeight, "MinesweBear");

	SetExitKey(KEY_NULL);

	gameInstance = new GameInstance();

	#if defined(PLATFORM_WEB)
		emscripten_set_main_loop(UpdateDrawFrame, 0, 1);

	#else
		SetTargetFPS(60);
		while (!WindowShouldClose() && GlobalState::isRunning)
		{

			UpdateDrawFrame();
		}
	#endif
	CloseWindow();
	return 0;
}
