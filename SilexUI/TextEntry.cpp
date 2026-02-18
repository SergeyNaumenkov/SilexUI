/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	TextEntry.cpp
 * Date		Created: 18.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Single Line Input fields that allow users to enter data into it.
 *****************************************************************************/

#include "TextEntry.h"

TextEntry::TextEntry()
{
	PrepareTextEntry();
}

TextEntry::TextEntry(Panel* parent) : Panel(parent)
{
	PrepareTextEntry();
}

TextEntry::~TextEntry()
{

}

// Prepare Text Entry
void TextEntry::PrepareTextEntry()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(120, 25));


}
