/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Input.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Input system for SilexUI
 *****************************************************************************/

#pragma once

#include <vector>
#include <queue>

#include "Panel.h"

enum class InputEventType
{
	MouseLeftButtonDown,
	MouseLeftButtonUp,

	MouseRightButtonDown,
	MouseRightButtonUp,

	MouseMove
};

struct InputEvent
{
	InputEventType type;
	int mMouseX, mMouseY;
	int mKeyboardDown[108];
	int mkeyboardUp[108];

	bool mIsLeftMouseDown;
	bool mIsLeftMouseUp;

	int mNewWindowWidth;
	int mNewWindowSizeHeight;
};

class Input
{
public:
	
	static Input* GetInstance()
	{
		static Input* input;
		if (!input)
			input = new Input();

		return input;
	}

	// Try force release all events from input
	void ForceReleaseAllEvents();

	// Capture mouse for this panel
	void CaptureMouse(Panel* capturePanel);

	// Initialize input for this widget
	void RegisterWidget(Panel* parent);

	// Add event to queue
	void AddEvent(InputEvent& event);

	// Process events
	void ProcessInputEvents();

protected:

	// Get panel by mouse coords
	Panel* GetTargetPanel(int x, int y);

	// Get target in child list 
	Panel* GetTargetInChilds(int x, int y, Panel* parent);

	// Process mouse move
	void ProcessMouseMove(const InputEvent& event);

	// Process mouse click
	void ProcessMouseClick(const InputEvent& event, bool isDown);

private:
	Input();
	~Input();

	std::vector<Panel*> mRegisteredWidgets;
	std::queue<InputEvent> mInputEvents;

	Panel* mCapturedPanel;
	Panel* mLastHovered;
	Panel* mLastPressedPanel;
	bool mIsMousePressed;
};