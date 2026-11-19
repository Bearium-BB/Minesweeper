#include <iostream>
#include <raylib.h>
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif
#include "GameInstance.hpp"
#include "GlobalState.hpp"
#include <iostream>

GameInstance* gameInstance = nullptr;
RenderTexture2D target;

const int screenWidth = 1920;
const int screenHeight = 1080;

void UpdateDrawFrame()
{
	gameInstance->Update();

	BeginTextureMode(target);
		ClearBackground(RAYWHITE);
		gameInstance->Draw();
	EndTextureMode();

	BeginDrawing();

		ClearBackground(BLACK);

		DrawTexturePro(
			target.texture,
			{ 0, 0, (float)screenWidth, - (float)screenHeight },
			{ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() },
			{ 0, 0 },
			0.0f,
			WHITE
		);

	EndDrawing();
}


int main()
{
    //std::cout << "Hello World!\n";

	SetTraceLogLevel(LOG_NONE);


	SetConfigFlags(FLAG_WINDOW_RESIZABLE);


	InitWindow(screenWidth, screenHeight, "MinesweBear");

	target = LoadRenderTexture(screenWidth, screenHeight);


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
