/*

	Copyright 2026 Sergey Naumenkov

	File: IRender.h
	Description: Shared interface for connetion Gui with render system
	Note: *null*

	Date: 08/02/2026

*/

#pragma once

#include <vector>
#include "FontData.h"

class IRender
{
public:
	virtual ~IRender() = default;

	// === Initialize === 
	virtual bool Initialize(void* wnd, float initWidth, float initHeight) = 0;
	virtual void Shutdown() = 0;

	// === Frame ===
	virtual void StartRender() = 0;
	virtual void EndRender() = 0;

	// === Textures ===
	virtual int CreateImageFromMemory(unsigned char* buffer, int width, int height, int channels) = 0;
	virtual void SetImage(int index) = 0;

	// === Draw functions
	virtual void AddFilledRect(float x, float y, float width, float height, unsigned long color) = 0;
	virtual void AddTriangle(float x, float y, float width, float height, unsigned long color) = 0;
	virtual void AddTexturedRect(float x, float y, float width, float height, unsigned long color) = 0;
	virtual void AddOutlineRect(float x, float y, float width, float height, unsigned long color) = 0;
	virtual void AddText(const char* text, float x, float y, unsigned long color, FontData*& font) = 0;

	// === Font ===
	virtual int CreateFontTextureFromMemory(unsigned char* buffer, int atlasWidth, int atlasHeight) = 0;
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

#define IRender_Version "SilexUI_Render_"