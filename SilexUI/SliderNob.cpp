/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Slider.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Help class for Slider
 *		It's just Nob supports dragging and user mouse input
 *****************************************************************************/

#include <algorithm>

#include "Slider.h"
#include "SliderNob.h"
#include "Input.h"

SliderNob::SliderNob(Panel* parent) : Panel(parent)
{
	PrepareSliderNob();
}

SliderNob::~SliderNob()
{

}

// Left mouse button is down
void SliderNob::OnMouseButtonDown(int x, int y, int mouseButton)
{
	Input::GetInstance()->CaptureMouse(this);
	mIsDragging = true;

	auto slider = GetParent();
	int localX = x - slider->GetPosition().x;
	mLastGrabX = localX - GetPosition().x;
}

void SliderNob::OnMouseMove(int x, int y)
{
	if (mIsDragging)
	{
		auto slider = GetParent();

		int localX = x - slider->GetPosition().x;

		int newX = localX - mLastGrabX;

		int minX = 0;
		int maxX = slider->GetSize().width - GetSize().width;
		newX = std::clamp(newX, minX, maxX);

		SetPosition(Vector2Pos(newX, (slider->GetSize().height - GetSize().height) / 2));

		if (mPositionChanged)
			mPositionChanged();
	}
}

// Left mouse button is up
void SliderNob::OnMouseButtonUp(int x, int y, int mouseButton)
{
	Input::GetInstance()->CaptureMouse(nullptr);
	mIsDragging = false;
}

// Set callback for Position changed
void SliderNob::OnPositionChanged(std::function<void()> callback)
{
	mPositionChanged = callback;
}

// Update Nob position 
void SliderNob::UpdatePosition(float currentValue)
{
	auto slider = static_cast<Slider*>(GetParent());
	if (!slider) return;

	// Get min max values
	float minVal = slider->GetMin();
	float maxVal = slider->GetMax();

	int minX = 0;
	int maxX = slider->GetSize().width - GetSize().width;

	// Normalize
	float t = (currentValue - minVal) / (maxVal - minVal);
	t = std::clamp(t, 0.0f, 1.0f);

	int newX = minX + (int)(t * (maxX - minX));

	// Set new position
	SetPosition(Vector2Pos(newX, (slider->GetSize().height - GetSize().height) / 2));

	mLastGrabX = 0;
}

// Prepare Slider Nob
void SliderNob::PrepareSliderNob()
{
	SetPosition(Vector2Pos(0, (GetParent()->GetSize().height - 30) / 2));
	SetSize(Vector2Size(30, 30));
	SetBackgroundColor(Color(23, 23, 23, 255));
	SetBackground(true);
}
