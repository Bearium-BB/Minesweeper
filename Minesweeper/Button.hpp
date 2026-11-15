#pragma once
#include "raylib.h"
#include <functional>
#include <string>


class Button
{
	public:
		Button();
		Button(Rectangle bounds, const std::string& text, std::function<void()> onClick = nullptr, int fontSize = 20);
		~Button();
		Rectangle bounds;
		std::string text;
		std::function<void()> onClick;

		int fontSize;
		Color normalColor;
		Color hoverColor;
		Color pressedColor;
		Color textColor;

		bool hasBeenClicked = false;
		
		void Update();
		void Draw() const;

	private:

};
