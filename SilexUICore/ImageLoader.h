#pragma once

#include "IRender.h"

struct ImageLoaderResult
{
	int width;
	int height;
	int channels;
	int textureIndex;
};

class ImageLoader
{
public:
	ImageLoader(IRender* render);
	~ImageLoader();

	// Load image from file
	ImageLoaderResult LoadFromFile(const char* filePath);

private:
	IRender* mRender;
};