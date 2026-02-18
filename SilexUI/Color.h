/*

	Copyright 2026 Sergey Naumenkov

	File: Color.h
	Description: Color impl for widgets
	Note: *null*

	Date: 09/02/2026

*/
#pragma once

class Color
{
public:
    Color() : r(255), g(255), b(255), a(255) {}
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha = 255)
        : r(red), g(green), b(blue), a(alpha) {
    }

    unsigned long ToLong() const
    {
        return (static_cast<unsigned long>(a) << 24) |
            (static_cast<unsigned long>(b) << 16) |
            (static_cast<unsigned long>(g) << 8) |
            static_cast<unsigned long>(r);
    }

    void ToFloat4(float outFloat4[4]) const
    {
        outFloat4[0] = r / 255.0f;
        outFloat4[1] = g / 255.0f;
        outFloat4[2] = b / 255.0f;
        outFloat4[3] = a / 255.0f;
    }

    unsigned char r, g, b, a;
};