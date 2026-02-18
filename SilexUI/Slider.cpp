/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Slider.cpp
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base Slider class
 *****************************************************************************/

#include "Slider.h"
#include <algorithm>

Slider::Slider()
{
	PrepareSlider();
}

Slider::Slider(Panel* parent) : Panel(parent)
{
	PrepareSlider();
}

Slider::~Slider()
{

}

// Draw background
void Slider::DrawBackground()
{
	// Draw background of slider
	Panel::DrawBackground();

	DrawFilledTrack();
}

// Enable/Disable draw filled of track
void Slider::SetDrawFilledTrack(bool state)
{
	mIsDrawFilledTrack = state;
}

// Set color for filled track
void Slider::SetFilledTrackColor(Color ftColor)
{
	mFilledTrackColor = ftColor;
}

// Set slider range
void Slider::SetRange(float min, float max)
{
	mMinValue = min;
	mMaxValue = max;
}

// Set value
void Slider::SetValue(float value)
{
	mValue = value;

	mSliderNob->UpdatePosition(value);
}

// Get Value
float Slider::GetValue()
{
	return mValue;
}

// Get max 
float Slider::GetMax()
{
	return mMaxValue;
}

// Get Min
float Slider::GetMin()
{
	return mMinValue;
}

void Slider::UpdateValuesBasedOnNoB()
{
	int nobRelativeX = mSliderNob->GetPosition().x - GetPosition().x;

	int availableWidth = GetSize().width - mSliderNob->GetSize().width;

	if (availableWidth <= 0) return;

	float t = (float)nobRelativeX / (float)availableWidth;

	t = std::clamp(t, 0.0f, 1.0f);

	mValue = GetMin() + t * (GetMax() - GetMin());
}

// Draw filled track
void Slider::DrawFilledTrack()
{
	if (!mIsDrawFilledTrack)
		return;

	// Draw filled track
	auto position = GetPosition();
	auto size = GetSize();

	GetRenderer()->AddFilledRect(position.x, position.y, position.x + mSliderNob->GetPosition().x, size.height, mFilledTrackColor.ToLong());
}

// Prepare Slider
void Slider::PrepareSlider()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(100, 15));
	SetBackground(true);

	SetDrawFilledTrack(true);
	SetFilledTrackColor(Color(10, 10, 10, 255));

	SetRange(0.0f, 100.f);

	// Add nob
	mSliderNob = new SliderNob(this);

	// Our slider needs to know when Nob has changed position in order to recalculate the value!
	mSliderNob->OnPositionChanged([this]() {UpdateValuesBasedOnNoB(); });
}
