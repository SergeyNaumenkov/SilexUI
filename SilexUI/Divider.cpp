/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Dividder.cpp
 * Date		Created: 18.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base divider
 *****************************************************************************/

#include "Divider.h"

Divider::Divider()
{
	PrepareDivider();
}

Divider::Divider(Panel* parent) : Panel(parent)
{
	PrepareDivider();
}

Divider::~Divider()
{

}

// Draw background
void Divider::DrawBackground()
{
	if (!IsBackgroundEnable())
		return;

	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetBackgroundColor().ToLong();

	if (mCurrentDividerOrientation == DividerOrientation::Horizontal)
	{
		// No swap, just add it
		GetRenderer()->AddFilledRect(position.x, position.y, size.width, size.height, color);
	}
	else
	{
		// Swap width and height
		GetRenderer()->AddFilledRect(position.x, position.y, size.height, size.width, color);
	}
}

// Set duvider orintation
void Divider::SetOrientation(DividerOrientation orientation)
{
	mCurrentDividerOrientation = orientation;
}

// Prepare divider
void Divider::PrepareDivider()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(120, 1));
	SetBackgroundColor(Color(23, 23, 23, 255));
	SetBorders(false);

	SetMouseInput(false);
	SetOrientation(DividerOrientation::Horizontal);
}
