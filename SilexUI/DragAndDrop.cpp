/*

	Copyright 2026 Sergey Naumenkov

	File: DragAndDrop.cpp
	Description: Drag And Drop impl
	Note: *null*

	Date: 11/02/2026

*/

#include "Panel.h"
#include "DragAndDrop.h"
#include "Input.h"

DragAndDrop::DragAndDrop()
{
	mDraggablePanel = nullptr;
	mLastX = mLastY = 0;
}

void DragAndDrop::OnMouseButtonDown(Panel* draggablePanel, int x, int y, int mouseButton)
{
	if (!draggablePanel)
		return;

	/*auto pos = draggablePanel->GetRelativePosition();
	mLastX = x - static_cast<int>(pos.x);
	mLastY = y - static_cast<int>(pos.y);
	mDraggablePanel = draggablePanel;*/
}

void DragAndDrop::OnMouseMove(Panel* draggablePanel, int x, int y)
{
	if (!mDraggablePanel)
		return;

	float xPosition = 0.0f;
	float yPosition = 0.0f;
	if (mDragAxis == DragAxis::All)
	{
		xPosition = float(x - mLastX);
		yPosition = float(y - mLastY);
	}
	else if (mDragAxis == DragAxis::Horizontal)
	{
		xPosition = float(x - mLastX);
		//yPosition = mDraggablePanel->GetRelativePosition().y;
	}
	else
	{
		//xPosition = mDraggablePanel->GetPosition().x;
		yPosition = float(y - mLastY);
	}

	//mDraggablePanel->SetPosition(Vector2Pos(xPosition, yPosition));
}

// Set drag axis
void DragAndDrop::SetDragAxis(DragAxis axis)
{
	mDragAxis = axis;
}

void DragAndDrop::OnMouseButtonUp(Panel* draggablePanel, int x, int y, int mouseButton)
{
	if (!mDraggablePanel)
		return;

	// Reset grabbed item
	mDraggablePanel = nullptr;
}
