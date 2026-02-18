/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Dividder.h
 * Date		Created: 18.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Base divider
 *****************************************************************************/

#pragma once

#include "Panel.h"

enum class DividerOrientation
{
	Horizontal,
	Vertical
};

class Divider : public Panel
{
public:
	Divider();
	Divider(Panel* parent);
	~Divider();

	// Draw background
	virtual void DrawBackground();

	// Set duvider orientation
	void SetOrientation(DividerOrientation orientation);

protected:

	// Prepare divider
	void PrepareDivider();

private:
	DividerOrientation mCurrentDividerOrientation;
};