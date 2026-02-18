#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "ImageLoader.h"

ImageLoader::ImageLoader(IRender* render)
{
	mRender = render;
}

ImageLoader::~ImageLoader()
{

}

// Load image from file
ImageLoaderResult ImageLoader::LoadFromFile(const char* filePath)
{
	ImageLoaderResult result = {};

	int width, height, channels;
	auto imageBuffer = stbi_load(filePath, &width, &height, &channels, 0);
	if (imageBuffer == nullptr)
	{
		printf("Failed load <%s>!\n", filePath);
		return result;
	}

	// Create texture in Render Backend
	auto idx = mRender->CreateImageFromMemory(imageBuffer, width, height, channels);
	if (idx == -1)
		printf("Failed create image texture!\n");

	stbi_image_free(imageBuffer);

	result.width = width;
	result.height = height;
	result.channels = channels;
	result.textureIndex = idx;
	return result;
}
