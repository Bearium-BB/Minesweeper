#include "InputTextBox.hpp"

InputTextBox::InputTextBox(Rectangle bounds, std::string text, std::string placeholder)
{
	this->bounds = bounds;
	this-> text = text;
	this->placeholder = placeholder;
}

void InputTextBox::Update()
{
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		if (CheckCollisionPointRec(GetMousePosition(), bounds))
		{
			isFocused = true;
		}
		else
		{
			isFocused = false;
		}
	}

	if (isFocused)
	{
		char key = GetCharPressed();
		while (key > 0)
		{
			if ((key >= 32) && (key <= 125) && (text.length() < 20)) // Limit input length
			{
				text += key;
			}
			key = GetCharPressed();
		}
		if (IsKeyPressed(KEY_BACKSPACE) && !text.empty())
		{
			text.pop_back();
		}
	}
}

void InputTextBox::Draw() const
{
	DrawRectangleRec(bounds, LIGHTGRAY);
	DrawRectangleLinesEx(bounds, 2, BLACK);
	if (text.empty()) 
	{
		DrawText(placeholder.c_str(), bounds.x + 5, bounds.y + 10, 20, GRAY);
	}
	else
	{
		DrawText(text.c_str(), bounds.x + 5, bounds.y + 10, 20, BLACK);
	}
}