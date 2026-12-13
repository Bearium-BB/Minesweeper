#include <iostream>
#include <raylib.h>
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif
#include "GameInstance.hpp"
#include "GlobalState.hpp"
#include <iostream>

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

//Reflection
//I completed this project in approximately one to three days, with a couple of additional days spent fixing bugs.I wouldn't say it's anything particularly impressive as a game.It's a very basic Minesweeper implementation.
// However, I'm happy that I was able to complete it in such a short period of time, allowing me to focus on other things.
//
//I am a little disappointed that I never added the icons I drew, mainly because it can be annoying to come back to a project just to add smaller details.Overall, though, I think it went pretty well.
//
//I particularly like the architecture of the project, aside from some issues with passing information between the different components.
// The reason I chose this architecture was to get a better understanding of Unreal's architecture and why certain systems are designed the way they are. For example, why Unreal uses Game Instance, Game Mode, Levels, and other systems in the way it does.
//
//I can understand why Unreal uses singletons for certain things, but I also think there are cases where dependency injection could be used instead.
// While this can make things a little more difficult to set up in a smaller project, I think it's something worth considering in larger projects, especially in a professional environment where reducing unnecessary dependencies and keeping systems loosely coupled becomes more important.
//
//As for the actual gameplay implementation, I didn't find the project particularly difficult. Once I had the grid and clicking functionality working, most of the remaining work involved basic Boolean checks and handling the different game states.
//
//One thing I would suggest for the assignment is including some marks specifically for texturing.I
// think making texturing a required part of the project would encourage students to put more effort into the visual presentation and could result in some much higher - quality projects.
//
//Overall, I think I did pretty well.Again, it's a very basic game and nothing particularly impressive, but I'm happy with how quickly I was able to complete it and what I learned from the project.