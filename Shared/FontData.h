/*

    Copyright 2026 Sergey Naumenkov

    File: FontData.h
    Description: Font Data
    Note: *null*

    Date: 09/02/2026

*/

#pragma once
#include <map>

struct FontCharRenderInfo
{
    int atlasPaddingX;
    int atlasPaddingY;
    int charWidth;
    int charHeight;

    float u0;
    float v0;
    float u1;
    float v1;

    unsigned char* charBitmapData;
};

struct GlyphData
{
    float width;
    float height;
    float bearingX;
    float bearingY;
    float advanced;

    float u0;
    float v0;
    float u1;
    float v1;
};

struct FontData
{
    bool isLoaded;
    int textureIndex;
    const char* fontPath;
    float fontSize;

    // Glyph info
    std::map<char, GlyphData> mGlyphs;
};