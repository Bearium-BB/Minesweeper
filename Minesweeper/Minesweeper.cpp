#include <iostream>
#include <raylib.h>
#include "GameInstance.hpp"

int main()
{
    std::cout << "Hello World!\n";
	const int screenWidth = 1920;
	const int screenHeight = 1080;

	InitWindow(screenWidth, screenHeight, "MinesweBear");
	SetTargetFPS(60);


	GameInstance gameInstance;


	while (!WindowShouldClose())
	{
		gameInstance.Update();
		BeginDrawing();
			ClearBackground(RAYWHITE);
			gameInstance.Draw();
		EndDrawing();


	}
	CloseWindow();
	return 0;
}
