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

#pragma once

#include <functional>
#include "Panel.h"

class SliderNob : public Panel
{
public:
	SliderNob(Panel* parent);
	~SliderNob();

	// Left mouse button is down
	virtual void OnMouseButtonDown(int x, int y, int mouseButton);

	virtual void OnMouseMove(int x, int y);

	// Left mouse button is up
	virtual void OnMouseButtonUp(int x, int y, int mouseButton); 

	// Set callback for Position changed
	void OnPositionChanged(std::function<void()> callback);

	// Update Nob position 
	void UpdatePosition(float currentValue);
protected:

	// Prepare Slider Nob
	void PrepareSliderNob();

private:
	bool mIsDragging;
	float mLastGrabX;
	std::function<void()> mPositionChanged;
};