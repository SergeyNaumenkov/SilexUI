/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	ProgressBar.h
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

#pragma once

#include "Panel.h"

class ProgressBar : public Panel
{
public:
	ProgressBar();
	ProgressBar(Panel* parent);
	~ProgressBar();

	// Draw background
	virtual void DrawBackground();

	// Draw foreground
	virtual void DrawForeground();

	// Set Range
	void SetRange(float min, float max);

	// Set value
	void SetValue(float newValue);
	float GetValue(); // Get value

protected:

	// Prepare Progress Bar
	void PrepareProgressBar();

	// Draw filled bar
	void DrawFilledBar();

private:
	float mMinValue;
	float mMaxValue;
	float mValue;
};