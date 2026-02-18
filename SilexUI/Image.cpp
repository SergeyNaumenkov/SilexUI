/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Image.cpp
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Image panel for drawing a image on the screen
 *****************************************************************************/

#include "Image.h"

Image::Image()
{
	PrepareImagePanel();
}

Image::Image(Panel* parent) : Panel(parent)
{
	PrepareImagePanel();
}

Image::~Image()
{

}

// Set image
void Image::SetImage(ImageResource*& imageResource)
{
	if (!imageResource)
		return;

	SetImage(imageResource->mRenderImageIndex);
}

// Set image by texture index
void Image::SetImage(int textureIndex)
{
	mRenderImageIndex = textureIndex;
}

// Draw background
void Image::DrawBackground()
{
	auto position = GetPosition();
	auto size = GetSize();
	auto color = GetBackgroundColor().ToLong();

	GetRenderer()->SetImage(mRenderImageIndex);
	GetRenderer()->AddTexturedRect(position.x, position.y, size.width, size.height, color);
}

// Prepare image panel
void Image::PrepareImagePanel()
{
	SetPosition(Vector2Pos(0, 0));
	SetSize(Vector2Size(100, 100));
	SetBackgroundColor(Color(255, 255, 255, 255));

}
