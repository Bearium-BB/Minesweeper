#pragma once
#include <raylib.h>
#include <string>

class InputTextBox
{
	public:
		InputTextBox() = default;
		InputTextBox(Rectangle bounds, std::string text, std::string placeholder);
		~InputTextBox() = default;

		std::string GetText() 
		{
			return text;
		}

		void Update();
		void Draw() const;

	private:
		Rectangle bounds;
		std::string text;
		std::string placeholder;
		bool isFocused = false;
};

