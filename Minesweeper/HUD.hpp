#pragma once
class HUD
{
	public:
		HUD();
		virtual  ~HUD() = default;

		virtual void Update() = 0;
		virtual void Draw() const = 0;

	private:

};