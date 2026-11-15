#pragma once
class GameMode;

class HUD
{
	public:
		HUD() = default;
		virtual  ~HUD() = default;

		virtual void Update() = 0;
		virtual void Draw() const = 0;

	private:

};