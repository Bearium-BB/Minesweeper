#pragma once
#include "HUD.hpp"
#include "GM_MinesweBear.hpp"

class HUD_MinesweBear : public HUD
{
	public:
		HUD_MinesweBear();
		HUD_MinesweBear(GM_MinesweBear* _gameMode);
		~HUD_MinesweBear() = default;

		void Update();
		void Draw() const;
	private:
		GM_MinesweBear* gameMode = nullptr;

		Button continueButton;
		Button backToMenuButton;
		Button exitButton;
};