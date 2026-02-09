/*

	Copyright 2026 Sergey Naumenkov

	File: Panel.cpp
	Description: Base widget for all ui controls
	Note: *null*

	Date: 08/02/2026

*/

#include "Panel.h"

Panel::Panel()
{

}

Panel::~Panel()
{
}

/// <summary>
/// Render widget
/// </summary>
void Panel::Render()
{
	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetColor().ToLong();

	SilexUIRenderer::GetRenderer()->DrawFilledRect(position.x, position.y, size.width, size.height, color);
}

/// <summary>
/// Set new position for widget
/// </summary>
/// <param name="newPosition">Vector2 with new position</param>
void Panel::SetPosition(Vector2Pos newPosition)
{
	mRelativePosition = newPosition;
}

/// <summary>
/// Set new size for widget
/// </summary>
/// <param name="newSize">Vector2 with new size</param>
void Panel::SetSize(Vector2Size newSize)
{
	mSize = newSize;
}

/// <summary>
/// Set color for widget
/// </summary>
/// <param name="clr">new color</param>
void Panel::SetColor(Color clr)
{
	mColor = clr;
}

/// <summary>
///  Get position for widget
/// </summary>
/// <returns>Vector2Pos</returns>
Vector2Pos Panel::GetPosition()
{
	return mRelativePosition;
}

/// <summary>
/// Get size for widget
/// </summary>
/// <returns>Vector2Size</returns>
Vector2Size Panel::GetSize()
{
	return mSize;
}

/// <summary>
/// Get Color for widget
/// </summary>
/// <returns>Current color</returns>
Color Panel::GetColor()
{
	return mColor;
}


