/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Panel.cpp
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base widget for another widgets
 *		All other widgets (buttons, labels, panels) inherit from this class.
 *****************************************************************************/

#include "Panel.h"

Panel::Panel()
{
	PreparePanel();
}

Panel::Panel(Panel* parent)
{
	PreparePanel();
	parent->AddChild(this);
}

Panel::~Panel()
{

}

// Add child to panel
void Panel::AddChild(Panel* child)
{
	child->mParent = this;
	mChilds.push_back(child);
}

// Get all childs
std::vector<Panel*> Panel::GetChilds()
{
	return mChilds;
}

// Get current parent
Panel* Panel::GetParent()
{
	return mParent;
}

// Set position
void Panel::SetPosition(Vector2Pos position)
{
	mRelativePosition = position;
}

// Get relative position
Vector2Pos Panel::GetPosition()
{
	if (GetParent() != nullptr)
	{
		return GetParent()->GetPosition() + mRelativePosition;
	}

	return mRelativePosition;
}

// Get absolute position
Vector2Pos Panel::GetRelativePosition()
{
	return mRelativePosition;
}

// Set size
void Panel::SetSize(Vector2Size size)
{
	mSize = size;
}

// Get size
Vector2Size Panel::GetSize()
{
	return mSize;
}

// Set background color
void Panel::SetBackgroundColor(Color newColor)
{
	mBackgroundColor = newColor;
}

// Enable/Disable background render
void Panel::SetBackground(bool isEnable)
{
	mIsBackgroundEnable = isEnable;
}

// Get Background draw flag
bool Panel::IsBackgroundEnable()
{
	return mIsBackgroundEnable;
}

// Get background color
Color Panel::GetBackgroundColor()
{
	return mBackgroundColor;
}

// Enable/Disable borders
void Panel::SetBorders(bool isEnable)
{
	mIsBorderEnable = isEnable;
}

// Set border color
void Panel::SetBorderColor(Color newBorderColor)
{
	mBorderColor = newBorderColor;
}

// Get border color
Color Panel::GetBorderColor()
{
	return mBorderColor;
}

// Get flag state for borders
bool Panel::IsBorderEnable()
{
	return mIsBorderEnable;
}

// Enable/Disable widget
void Panel::SetEnable(bool isEnable)
{
	mIsEnable = isEnable;
}

// Get enable state flag for this widget
bool Panel::IsEnabled()
{
	return mIsEnable;
}

// Set padding
void Panel::SetPadding(float padding)
{
	mPadding = padding;
}

// Get padding
float Panel::GetPadding()
{
	return mPadding;
}

// Set margin
void Panel::SetMargin(float margin)
{
	mMargin = margin;
}

// Get margin
float Panel::GetMargin()
{
	return mMargin;
}

// Render this panel
void Panel::Draw()
{
	DrawBackground();
	DrawForeground();
	DrawBorders();

	// Draw childs
	for (auto& child : GetChilds())
	{
		child->Draw();
	}
}

// Draw background
void Panel::DrawBackground()
{
	if (!IsBackgroundEnable())
		return;

	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetBackgroundColor().ToLong();

	GetRenderer()->AddFilledRect(position.x, position.y, size.width, size.height, color);
}

// Draw foreground
void Panel::DrawForeground()
{
	// Panel is not draw foreground content
}

// Draw borders
void Panel::DrawBorders()
{
	if (!IsBorderEnable())
		return;

	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetBorderColor().ToLong();

	GetRenderer()->AddOutlineRect(position.x, position.y, size.width, size.height, color);
}

// Check contain points
bool Panel::ContainsPoint(int x, int y)
{
	return IsContains(x, y, GetPosition(), GetSize());
}

// Enable/Disable mouse input for panel
void Panel::SetMouseInput(bool state)
{
	mIsMouseInputEnable = state;
}

// Get Mouse input state flag
bool Panel::IsMouseInputEnable()
{
	return mIsMouseInputEnable;
}

// Mouse move
void Panel::OnMouseMove(int x, int y)
{
}

// Mouse move
void Panel::OnMouseEnter(int x, int y)
{
	mIsHovered = true;
}

// Mouse leve a panel
void Panel::OnMouseLeave()
{
	mIsHovered = false;
}

// Left mouse button is down
void Panel::OnMouseButtonDown(int x, int y, int mouseButton)
{
	mIsPressed = true;
}

// Left mouse button is up
void Panel::OnMouseButtonUp(int x, int y, int mouseButton)
{
	mIsPressed = false;
}

// Panel is Capture mouse
void Panel::OnMouseCaptureGained()
{

}

// Pane is lost Captured mouse
void Panel::OnMouseCaptureLost()
{

}

// Is panel hovered
bool Panel::IsHovered()
{
	return mIsHovered;
}

// Is Panel pressed
bool Panel::IsPressed()
{
	return mIsPressed;
}

// Prepare panel
void Panel::PreparePanel()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(100, 100));

	// Enable background
	SetBackground(true);
	SetBackgroundColor(Color(43, 43, 43, 255));

	// Enable borders
	SetBorders(true);
	SetBorderColor(Color(74, 74, 74, 255));

	// By default mouse input is enable
	SetMouseInput(true);

	// By default is enabled
	SetEnable(true);
}
