/*

	Copyright 2026 Sergey Naumenkov

	File: Vertex.h
	Description: Shared struct for all backend renderers
	Note: *null*

	Date: 08/02/2026

*/

#pragma once

/// <summary>
/// Struct with 3 vars
/// </summary>
struct Float3
{
	Float3() { x = y = z = 0; }
	Float3(float inX, float inY, float inZ)
	{
		x = inX;
		y = inY;
		z = inZ;
	}

	float x;
	float y;
	float z;
};

/// <summary>
/// Struct with 2 vars
/// </summary>
struct Float2
{
	Float2() { x = y = 0; }
	Float2(float inX, float inY)
	{
		x = inX;
		y = inY;
	}

	float x;
	float y;
};

/// <summary>
/// Vertex data for rendering
/// </summary>
struct Vertex
{
	Vertex() { position = {}; uv = {}; color = 0; }
	Vertex(Float3 pos, Float2 uvv, unsigned long clr)
	{
		position = pos;
		uv = uvv;
		color = clr;
	}

	Float3 position;
	Float2 uv;
	unsigned long color;
};