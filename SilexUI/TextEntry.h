/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	TextEntry.h
 * Date		Created: 18.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Single Line Input fields that allow users to enter data into it.
 *****************************************************************************/

#pragma once

#include "Panel.h"

class TextEntry : public Panel
{
public:
	TextEntry();
	TextEntry(Panel* parent);
	~TextEntry();

protected:

	// Prepare Text Entry
	void PrepareTextEntry();

private:

};