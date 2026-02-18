/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Text.cpp
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base Text
 *****************************************************************************/

#include "Text.h"

Text::Text()
{
	PrepareText();
}

Text::Text(Panel* parent) : Panel(parent)
{
	PrepareText();
}

Text::~Text()
{

}

// Set string
void Text::SetText(const char* newStringContent)
{
	mTextContent = newStringContent;
}

// Set text color
void Text::SetTextColor(Color textColor)
{
	mTextColor = textColor;
}

// Set font
void Text::SetFont(FontResource*& font)
{
	mFontResource = font;
}

// Draw background
void Text::DrawBackground()
{
	if (!IsBackgroundEnable())
		return;

	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetBackgroundColor().ToLong();

	GetRenderer()->AddFilledRect(position.x, position.y, size.width, size.height, color);
}

// Draw foreground
void Text::DrawForeground()
{
	if (!mFontResource || !mFontResource->mFontData->isLoaded)
	{
		printf("Text:DrawForeground: FontResource is nullptr or Font is not loaded!\n");
		return;
	}

	auto position = GetPosition();
	auto size = GetSize();
	auto color = mTextColor.ToLong();

	// If text have a parent and parent is disabled - change color
	if (GetParent() && !GetParent()->IsEnabled())
		color = Color(155, 155, 155, 200).ToLong();

	GetRenderer()->SetImage(mFontResource->mTextureIndex);
	GetRenderer()->AddText(mTextContent, position.x, position.y, color, mFontResource->mFontData);
}

// Prepare Text
void Text::PrepareText()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(0, 0));
	SetTextColor(Color(255, 255, 255, 255));

	// By default for text background is disabled
	SetBackground(false);
	SetBorders(false);

	// By default mouse input is disable
	SetMouseInput(false);
}
