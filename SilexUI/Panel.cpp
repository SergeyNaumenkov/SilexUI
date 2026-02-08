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
	gRenderSystem->DrawFilledRect(position.x, position.y, size.width, size.height, 0);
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


