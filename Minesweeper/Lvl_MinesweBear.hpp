#pragma once
#include "Level.hpp"

class Lvl_MinesweBear : public Level
{
public:
	Lvl_MinesweBear();
	Lvl_MinesweBear(GameInstance* gameInstance, int sizeX, int sizeY, int numMines);
	~Lvl_MinesweBear() = default;
	void Update() override;
	void Draw() const override;
private:

};