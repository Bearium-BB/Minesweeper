#include <iostream>
#include <raylib.h>
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif
#include "GameInstance.hpp"
#include "GlobalState.hpp"
#include <iostream>
#include "sqlite3.h"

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

    sqlite3* db;

    // 1. Open (or create) the local database file
    if (sqlite3_open("example.db", &db) != SQLITE_OK) {
        std::cerr << "Error opening DB: " << sqlite3_errmsg(db) << "\n";
        return 1;
    }

    // 2. Execute a simple SQL command (CREATE / INSERT)
    const char* sql = "CREATE TABLE IF NOT EXISTS users (id INT, name TEXT);"
        "INSERT INTO users VALUES (1, 'Alice');";
    char* errMsg = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "SQL Error: " << errMsg << "\n";
        sqlite3_free(errMsg);
    }

    // 3. Query data safely using a prepared statement
    sqlite3_stmt* stmt;
    const char* query = "SELECT id, name FROM users;";
    if (sqlite3_prepare_v2(db, query, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char* name = sqlite3_column_text(stmt, 1);
            std::cout << "ID: " << id << ", Name: " << name << "\n";
        }
    }

    // 4. Clean up resources
    sqlite3_finalize(stmt);
    sqlite3_close(db);
 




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
