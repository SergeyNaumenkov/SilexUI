/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Vector2.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Vector class for stores Position and Size of widget.
 *****************************************************************************/

#pragma once

struct Vector2Pos
{
    float x;
    float y;

    Vector2Pos operator+(Vector2Pos right)
    {
        return Vector2Pos({ x + right.x, y + right.y });
    }

    Vector2Pos operator-(Vector2Pos right)
    {
        return Vector2Pos({ x - right.x, y - right.y });
    }

    bool operator!=(Vector2Pos right)
    {
        return
            x != right.x &&
            y != right.y;
    }
};

struct Vector2Size
{
    float width;
    float height;
};

// Util function
inline bool IsContains(int mouseX, int mouseY, Vector2Pos position, Vector2Size size)
{
    if (mouseX >= position.x && mouseX <= position.x + size.width &&
        mouseY >= position.y && mouseY <= position.y + size.height)
    {
        return true;
    }
    else
    {
        return false;
    }
}