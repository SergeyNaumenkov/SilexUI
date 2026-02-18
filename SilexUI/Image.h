/*****************************************************************************
 * Copyright (c) 2025 Sergey Naumenkov
 *
 * File:	Image.h
 * Date		Created: 17.02.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *   Image panel for drawing a image on the screen
 *****************************************************************************/

#pragma once

#include "Panel.h"
#include "../SilexUICore/IResourceManager.h"

class Image : public Panel
{
public:
	Image();
	Image(Panel* parent);
	~Image();

	// Set image
	void SetImage(ImageResource*& imageResource);
	void SetImage(int textureIndex); // Set image by texture index

	// Draw background
	virtual void DrawBackground();

protected:

	// Prepare image panel
	void PrepareImagePanel();

private:
	int mRenderImageIndex;
};