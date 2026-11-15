#pragma once
#include "HUD.hpp"
#include "Button.hpp"
#include "GameMode.hpp"
#include "GameInstance.hpp"

class GM_MainMenu : public GameMode
{
	public:
		GM_MainMenu();
		GM_MainMenu(GameInstance* game);
		~GM_MainMenu() = default;
		void Update();	
		void Draw() const;
		
		Button buttonStart;
		Button buttonEnd;
	private:
};
