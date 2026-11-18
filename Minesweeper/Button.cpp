#include "Button.hpp"
#include "GlobalState.hpp"

Button::Button()
	: bounds{ 0, 0, 0, 0 },
	text(),
	onClick(nullptr),
	fontSize(20),
	normalColor(LIGHTGRAY),
	hoverColor(GRAY),
	pressedColor(DARKGRAY),
	textColor(BLACK),
	hasBeenClicked(false)
{}

Button::Button(Rectangle bounds, const std::string& text, std::function<void()> onClick, int fontSize)
	: bounds(bounds),
	text(text),
	onClick(onClick),
	fontSize(fontSize),
	normalColor(LIGHTGRAY),
	hoverColor(GRAY),
	pressedColor(DARKGRAY),
	textColor(BLACK),
	hasBeenClicked(false)
{}

Button::~Button()
{

}



void Button::Update()
{
	const bool hovering = CheckCollisionPointRec(GetMousePosition(), bounds);

	if (hovering && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		if (!hasBeenClicked && !GlobalState::buttonPressed)
		{
			hasBeenClicked = true;
			GlobalState::buttonPressed = true;
			if (onClick) onClick();
		}
	}
	else if (IsMouseButtonUp(MOUSE_BUTTON_LEFT))
	{
		hasBeenClicked = false;
		GlobalState::buttonPressed = false;
	}

}

void Button::Draw() const
{
	Color buttonColor = normalColor;
	if (CheckCollisionPointRec(GetMousePosition(), bounds))
	{
		buttonColor = hoverColor;
		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		{
			buttonColor = pressedColor;
		}
	}
	DrawRectangleRec(bounds, buttonColor);
	int textWidth = MeasureText(text.c_str(), fontSize);
	int textX = bounds.x + (bounds.width - textWidth) / 2;
	int textY = bounds.y + (bounds.height - fontSize) / 2;
	DrawText(text.c_str(), textX, textY, fontSize, textColor);
}