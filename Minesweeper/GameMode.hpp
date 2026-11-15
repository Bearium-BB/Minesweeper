#pragma once

#include "HUD.hpp"
class GameInstance;

class GameMode
{
	public:
		GameMode() = default;
		virtual  ~GameMode() = default;

		virtual void Update() = 0;
		virtual void Draw() const = 0;

	private:

	protected:
		HUD* _HUD = nullptr;
		GameInstance* gameInstance = nullptr;
};
