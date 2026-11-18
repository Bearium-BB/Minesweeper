#pragma once
#include "Level.hpp"

class Lvl_DifficultySelection : public Level
{
public:
	Lvl_DifficultySelection();
	Lvl_DifficultySelection(GameInstance* gameInstance);
	~Lvl_DifficultySelection() = default;
	void Update() override;
	void Draw() const override;
private:

};