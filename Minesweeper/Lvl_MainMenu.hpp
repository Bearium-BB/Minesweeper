#pragma once
#include "Level.hpp"

class Lvl_MainMenu : public Level
{
	public:
		Lvl_MainMenu();
		Lvl_MainMenu(GameInstance* gameInstance);
		~Lvl_MainMenu() = default;
		void Update() override;
		void Draw() const override;
	private:

};