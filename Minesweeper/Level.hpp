#pragma once
#include "GameMode.hpp"

class Level
{
	public:
		Level();
		virtual  ~Level() = default;

		virtual void Update() = 0;
		virtual void Draw() const = 0;

	private:

	protected: 
		GameMode* _GameMode = nullptr;
		GameInstance* gameInstance = nullptr;
};