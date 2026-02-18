/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Slider.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base Slider class 
 *****************************************************************************/

#pragma once

#include "Panel.h"
#include "SliderNob.h"

class Slider : public Panel
{
public:
	Slider();
	Slider(Panel* parent);
	~Slider();

	// Draw background
	virtual void DrawBackground();

	// Enable/Disable draw filled of track
	void SetDrawFilledTrack(bool state);
	void SetFilledTrackColor(Color ftColor); // Set color for filled track

	// Set slider range
	void SetRange(float min, float max);

	// Set value
	void SetValue(float value);
	float GetValue(); // Get Value

	// Get max 
	float GetMax();
	float GetMin();	// Get Min

	void UpdateValuesBasedOnNoB();

protected:

	// Draw filled track
	void DrawFilledTrack();

	// Prepare Slider
	void PrepareSlider();

private:
	float mValue;
	float mMinValue;
	float mMaxValue;

	bool mIsDrawFilledTrack;

	Color mFilledTrackColor;

	// Slider nob
	SliderNob* mSliderNob;
};