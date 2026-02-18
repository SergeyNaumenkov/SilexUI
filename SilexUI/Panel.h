/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Panel.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 * 
 * Description:
 *   Base widget for another widgets
 *		All other widgets (buttons, labels, panels) inherit from this class.
 *****************************************************************************/

#pragma once

#include <vector>
#include "Vector2.h"
#include "Color.h"
#include "IRender.h"

class Panel
{
public:
	Panel();
	Panel(Panel* parent);
	~Panel();

	// Add child to panel
	virtual void AddChild(Panel* child);
	virtual std::vector<Panel*> GetChilds(); // Get all childs
	virtual Panel* GetParent(); // Get current parent

	// Set position
	virtual void SetPosition(Vector2Pos position);
	virtual Vector2Pos GetPosition(); // Get absolute position
	virtual Vector2Pos GetRelativePosition(); // Get relative position

	// Set size
	virtual void SetSize(Vector2Size size); 
	virtual Vector2Size GetSize(); // Get size

	// Set background color
	virtual void SetBackgroundColor(Color newColor);
	virtual void SetBackground(bool isEnable); // Enable/Disable background render
	virtual bool IsBackgroundEnable(); // Get Background draw flag
	virtual Color GetBackgroundColor(); // Get background color

	// Enable/Disable borders
	virtual void SetBorders(bool isEnable);
	virtual void SetBorderColor(Color newBorderColor); // Set border color
	virtual Color GetBorderColor(); // Get border color
	virtual bool IsBorderEnable(); // Get flag state for borders

	// Enable/Disable widget
	virtual void SetEnable(bool isEnable);
	virtual bool IsEnabled(); // Get enable state flag for this widget

	// Set padding
	virtual void SetPadding(float padding);
	virtual float GetPadding(); // Get padding

	// Set margin
	virtual void SetMargin(float margin);
	virtual float GetMargin(); // Get margin

	// Draw this panel
	virtual void Draw();

	// Draw background
	virtual void DrawBackground();
	
	// Draw foreground
	virtual void DrawForeground();

	// Draw borders
	virtual void DrawBorders();
	
	// Check contain points
	bool ContainsPoint(int x, int y);

	// Enable/Disable mouse input for panel
	virtual void SetMouseInput(bool state);
	virtual bool IsMouseInputEnable(); // Get Mouse input state flag

	// Input system events
	// Mouse move
	virtual void OnMouseMove(int x, int y);
	virtual void OnMouseEnter(int x, int y);
	virtual void OnMouseLeave(); // Mouse leve a panel

	// Mouse click events
	// Left mouse button is down
	virtual void OnMouseButtonDown(int x, int y, int mouseButton);
	virtual void OnMouseButtonUp(int x, int y, int mouseButton); // Left mouse button is up
	virtual void OnMouseCaptureGained(); // Panel is Capture mouse
	virtual void OnMouseCaptureLost(); // Pane is lost Captured mouse

	// Is panel hovered
	virtual bool IsHovered();
	virtual bool IsPressed(); // Is Panel pressed

protected:

	// Prepare panel
	void PreparePanel();

private:
	std::vector<Panel*> mChilds;
	Panel* mParent;

	Vector2Pos mRelativePosition;
	Vector2Size mSize;

	Color mBackgroundColor;
	Color mBorderColor;

	bool mIsBackgroundEnable;
	bool mIsBorderEnable;
	bool mIsHovered;
	bool mIsPressed;
	bool mIsMouseInputEnable;
	bool mIsEnable;

	float mMargin;
	float mPadding;
};