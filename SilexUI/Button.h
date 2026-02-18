/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Button.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Clickable button with Text support
 *****************************************************************************/

#pragma once

#include "Panel.h"
#include "Text.h"

class Button : public Panel
{
public:
	Button();
	Button(Panel* parent);
	~Button();

	// Draw background
	virtual void DrawBackground();

	// Get pointer on the text child
	Text* GetTextContent();

protected:

	// Prepare button
	void PrepareButton();

private:
	bool mIsHovered;
	bool mIsPressed;

	Text* mTextContent;
};