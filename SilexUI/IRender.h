/*

	Copyright 2026 Sergey Naumenkov

	File: IRender.h
	Description: Shared interface for connetion Gui with render system
	Note: *null*

	Date: 08/02/2026

*/

#pragma once

namespace SilexUIRenderer
{
	class IRender
	{
	public:

		virtual void DrawFilledRect(float x, float y, float width, float height, long color) = 0;
		virtual void DrawOutlineRect(float x, float y, float width, float height, long color) = 0;

	};

	// Get current renderer
	inline IRender*& GetRenderer()
	{
		static IRender* render = nullptr;
		return render;
	}

	// Initialize renderer
	inline void InitializeRenderer(IRender* render)
	{
		GetRenderer() = render;
	}
}
