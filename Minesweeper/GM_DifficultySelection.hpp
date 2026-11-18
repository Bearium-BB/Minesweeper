#pragma once
#include "HUD.hpp"
#include "Button.hpp"
#include "GameMode.hpp"
#include "GameInstance.hpp"

class GM_DifficultySelection : public GameMode
{
	public:
		GM_DifficultySelection();
		GM_DifficultySelection(GameInstance* game);
		~GM_DifficultySelection() = default;
		void Update();
		void Draw() const;

		Button buttonHard;
		Button buttonMedium;
		Button buttonEasy;
		Button buttonBack;
	private:

};
