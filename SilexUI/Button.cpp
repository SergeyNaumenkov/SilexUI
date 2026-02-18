/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Button.cpp
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Clickable button with Text support
 *****************************************************************************/

#include "Button.h"

Button::Button()
{
	PrepareButton();
}

Button::Button(Panel* parent) : Panel(parent)
{
	PrepareButton();
}

Button::~Button()
{

}

// Draw background
void Button::DrawBackground()
{
	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetBackgroundColor().ToLong();
	if (IsHovered())
		color = Color(63, 63, 63, 255).ToLong();

	if (IsPressed())
		color = Color(123, 123, 123, 255).ToLong();

	if (!IsEnabled())
		color = Color(72, 72, 72, 255).ToLong();


	GetRenderer()->AddFilledRect(position.x, position.y, size.width, size.height, color);
}

// Get pointer on the text child
Text* Button::GetTextContent()
{
	return mTextContent;
}

// Prepare button
void Button::PrepareButton()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(120, 32));
	SetBackgroundColor(Color(43, 43, 43, 255));

	// Add text 
	mTextContent = new Text(this);
}
