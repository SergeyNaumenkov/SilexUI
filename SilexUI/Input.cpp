/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Input.cpp
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Input system for SilexUI
 *****************************************************************************/

#include "Input.h"

Input::Input()
{

}

Input::~Input()
{

}

// Try force release all events from input
void Input::ForceReleaseAllEvents()
{
	while (!mInputEvents.empty())
	{
		mInputEvents.pop();
	}

	if (mLastHovered)
	{
		mLastHovered->OnMouseLeave();
	}
	if (mLastPressedPanel)
	{
		mLastPressedPanel->OnMouseButtonUp(0, 0, 0);
	}

	mCapturedPanel = nullptr;
	mLastHovered = nullptr;
	mLastPressedPanel = nullptr;
}

// Capture mouse for this panel
void Input::CaptureMouse(Panel* capturePanel)
{
	if (mCapturedPanel == capturePanel)
		return;

	if (mCapturedPanel && mCapturedPanel != capturePanel)
		mCapturedPanel->OnMouseCaptureLost();

	mCapturedPanel = capturePanel;

	if (mCapturedPanel)
	{
		mCapturedPanel->OnMouseCaptureGained();
	}
}

// Initialize input for this widget
void Input::RegisterWidget(Panel* parent)
{
	mRegisteredWidgets.push_back(parent);
}

// Add event to queue
void Input::AddEvent(InputEvent& event)
{
	mInputEvents.push(event);
}

// Process events
void Input::ProcessInputEvents()
{
	while (!mInputEvents.empty())
	{
		const auto& event = mInputEvents.front();
		switch (event.type)
		{
		case InputEventType::MouseMove:
			ProcessMouseMove(event);
			break;

		case InputEventType::MouseLeftButtonDown:
			ProcessMouseClick(event, true);
			break;

		case InputEventType::MouseLeftButtonUp:
			ProcessMouseClick(event, false);
			break;
		default:
			break;
		}

		mInputEvents.pop();
	}
}

// Get panel by mouse coords
Panel* Input::GetTargetPanel(int x, int y)
{
	for (const auto& p : mRegisteredWidgets)
	{
		auto found = GetTargetInChilds(x, y, p);
		if (found)
			return found;
	}

	return nullptr;
}

// Get target in child list 
Panel* Input::GetTargetInChilds(int x, int y, Panel* parent)
{
	if (!parent->IsMouseInputEnable() || !parent->IsEnabled())
		return nullptr;


	for (const auto& child : parent->GetChilds())
	{
		Panel* found = GetTargetInChilds(x, y, child);
		if (found)
			return found;
	}


	if (parent->ContainsPoint(x, y))
		return parent;

	return nullptr;
}

// Process mouse move
void Input::ProcessMouseMove(const InputEvent& event)
{
	auto target = GetTargetPanel(event.mMouseX, event.mMouseY);
	if (!target)
		return;

	if (mCapturedPanel)
	{
		mCapturedPanel->OnMouseMove(event.mMouseX, event.mMouseY);
		return; // Skip all widgets because Capture Panel is redirect all events to itself
	}

	// Send event
	if (!mIsMousePressed)
	{
		if (target != mLastHovered)
		{
			if (mLastHovered)
				mLastHovered->OnMouseLeave();

			if (target)
				target->OnMouseEnter(event.mMouseX, event.mMouseY);

			mLastHovered = target;
		}
	}
	else
	{
		if (mLastHovered)
		{
			if (mLastHovered != target)
			{
				mLastHovered->OnMouseButtonUp(event.mMouseX, event.mMouseY, 0);
				mLastHovered->OnMouseLeave();
			}
		}
	}

	if (target)
		target->OnMouseMove(event.mMouseX, event.mMouseY);
}

// Process mouse click
void Input::ProcessMouseClick(const InputEvent& event, bool isDown)
{
	if (isDown)
	{
		mIsMousePressed = true;
		mLastPressedPanel = GetTargetPanel(event.mMouseX, event.mMouseY);
		if (mLastHovered)
		{
			mLastHovered->OnMouseButtonDown(event.mMouseX, event.mMouseY, 0);
		}
	}
	else
	{
		if (mLastPressedPanel)
		{
			mLastPressedPanel->OnMouseButtonUp(event.mMouseX, event.mMouseY, 0);

			mLastPressedPanel = nullptr;
		}
		mIsMousePressed = false;

		auto target = GetTargetPanel(event.mMouseX, event.mMouseY);
		if (target != mLastHovered)
		{
			if (mLastHovered)
				mLastHovered->OnMouseLeave();
			if (target)
				target->OnMouseEnter(event.mMouseX, event.mMouseY);
			mLastHovered = target;
		}
	}
}
