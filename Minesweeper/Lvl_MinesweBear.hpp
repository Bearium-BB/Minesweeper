#pragma once
#include "Level.hpp"

class Lvl_MinesweBear : public Level
{
public:
	Lvl_MinesweBear();
	Lvl_MinesweBear(GameInstance* gameInstance);
	~Lvl_MinesweBear() = default;
	void Update() override;
	void Draw() const override;
private:

};