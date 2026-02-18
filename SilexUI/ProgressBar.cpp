/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	ProgressBar.cpp
 * Date		Created: 18.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		ProgressBar provides a horizontal or vertical bar that fills according to
 *		the current progress value (from MIN to MAX).
 *		It can be used for loading screens,
 *		health bars, experience points, or any gradual process.
 *****************************************************************************/

#include "ProgressBar.h"

ProgressBar::ProgressBar()
{
	PrepareProgressBar();
}

ProgressBar::ProgressBar(Panel* parent) : Panel(parent)
{
	PrepareProgressBar();
}

ProgressBar::~ProgressBar()
{
}

// Draw background
void ProgressBar::DrawBackground()
{
	Panel::DrawBackground();
}

// Draw foreground
void ProgressBar::DrawForeground()
{
	// Draw filled rect
	DrawFilledBar();
}

// Set Range
void ProgressBar::SetRange(float min, float max)
{
	mMinValue = min;
	mMaxValue = max;
}

// Set value
void ProgressBar::SetValue(float newValue)
{
	if (newValue > mMaxValue)
		mValue = mMaxValue;
	else if (newValue < mMinValue)
		mValue = mMinValue;
	else
		mValue = newValue;
}

// Get value
float ProgressBar::GetValue()
{
	return mValue;
}

// Prepare Progress Bar
void ProgressBar::PrepareProgressBar()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(120, 10));
	SetRange(0.0f, 100.f);
}

// Draw filled bar
void ProgressBar::DrawFilledBar()
{
	auto position = GetPosition();
	auto size = GetSize();
	auto color = Color(255, 255, 0, 255).ToLong();

	float fl = size.width * (mValue - mMinValue) / (mMaxValue - mMinValue);
	GetRenderer()->AddFilledRect(position.x, position.y, fl, size.height, color);
}
