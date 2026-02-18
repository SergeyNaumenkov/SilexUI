/*

	Copyright 2026 Sergey Naumenkov

	File: DragAndDrop.h
	Description: Drag And Drop impl
	Note: *null*

	Date: 11/02/2026

*/

#pragma once

class Panel;

class IDragAndDrop
{
public:

	virtual ~IDragAndDrop() = default;

	// Mouse Events
	virtual void OnMouseButtonDown(Panel* draggablePanel, int x, int y, int mouseButton) = 0;
	virtual void OnMouseButtonUp(Panel* draggablePanel, int x, int y, int mouseButton) = 0;
	virtual void OnMouseMove(Panel* draggablePanel, int x, int y) = 0;

};

enum class DragAxis
{
	All,
	Vertical,
	Horizontal
};

class DragAndDrop : public IDragAndDrop
{
public:
	DragAndDrop();

	virtual void OnMouseButtonDown(Panel* draggablePanel, int x, int y, int mouseButton);
	virtual void OnMouseButtonUp(Panel* draggablePanel, int x, int y, int mouseButton);
	virtual void OnMouseMove(Panel* draggablePanel, int x, int y);

	// Set drag axis
	void SetDragAxis(DragAxis axis);

private:
	Panel* mDraggablePanel;
	int mLastX;
	int mLastY;

	DragAxis mDragAxis;
};