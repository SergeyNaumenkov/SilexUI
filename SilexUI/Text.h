/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Text.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base Text
 *****************************************************************************/

#pragma once

#include "Panel.h"
#include "../SilexUICore/IResourceManager.h"

class Text : public Panel
{
public:
	Text();
	Text(Panel* parent);
	~Text();

	// Set string
	void SetText(const char* newStringContent);

	// Set text color
	void SetTextColor(Color textColor);

	// Set font
	void SetFont(FontResource*& font);

	// Draw background
	virtual void DrawBackground();

	// Draw foreground
	virtual void DrawForeground();

protected:

	// Prepare Text
	void PrepareText();

private:
	FontResource* mFontResource;
	const char* mTextContent;
	Color mTextColor;
};
