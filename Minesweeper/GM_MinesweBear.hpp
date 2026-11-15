#pragma once
#include "GameMode.hpp"
#include "GameInstance.hpp"
#include <vector>
#include "MinesweBearCell.hpp"
#include <raylib.h>

class GM_MinesweBear : public GameMode
{
	public:
		GM_MinesweBear();
		GM_MinesweBear(GameInstance* game);
		~GM_MinesweBear() = default;
		void Update();
		void Draw() const;

	private:
		int size = 9;

		static constexpr int cellSize = 100;

		int GridPixels() const;

		Vector2 GridOrigin() const;

		bool CellAt(Vector2 pos, int& row, int& col) const;

		void PlaceMine(int row, int col);

		void FloodFill(int row, int col);

		std::vector<std::vector<MinesweBearCell>> grid;


};
