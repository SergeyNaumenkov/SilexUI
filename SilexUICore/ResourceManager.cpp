#include <iostream>

#include "ResourceManager.h"
#include "TTFFontLoader.h"
#include "ImageLoader.h"

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
}

// Load font from .ttf file
FontResource* ResourceManager::LoadFontFromFile(const char* localName, const char* filePath, float requestSize)
{
	// Try find 
	auto res = GetResourceByName(localName);
	if (res)
	{
		printf("Resource(%s) is found! reused!\n", localName);
		return static_cast<FontResource*>(res);
	}

	TTFFontLoader ttf = { mCurrentRender };
	auto font = ttf.LoadFromFile(filePath, requestSize);

	// if loaded add to map
	if (font->isLoaded)
	{
		auto fontResource = new FontResource(localName, font, requestSize, font->textureIndex);
		mResources[localName] = fontResource;
		return fontResource;
	}

	return nullptr;
}

// Load image from file
ImageResource* ResourceManager::LoadImageFromFile(const char* localName, const char* filePath)
{
	// Try find 
	auto res = GetResourceByName(localName);
	if (res)
	{
		printf("Resource(%s) is found! reused!\n", localName);
		return static_cast<ImageResource*>(res);
	}

	ImageLoader imageLoader = { mCurrentRender };
	auto result = imageLoader.LoadFromFile(filePath);
	if (result.textureIndex == -1)
		return nullptr;

	// Create image resource
	auto imageResource = new ImageResource(localName, result.width, result.height, result.channels, result.textureIndex);
	printf("Image resource was loaded!; Data(width: %i, height: %i, channels: %i!\n", result.width, result.height, result.channels);
	mResources[localName] = imageResource;

	return imageResource;
}

// Unload resource
void ResourceManager::UnloadResource(const char* localName)
{
	auto it = mResources.find(localName);
	if (it != mResources.end())
	{
		delete it->second;
		it->second = nullptr;
		mResources.erase(it);
	}
}

// Unload resource
void ResourceManager::UnloadResource(Resource* resource)
{
	if (!resource)
		return;

	auto it = mResources.find(resource->GetName());
	if (it != mResources.end())
	{
		delete it->second;
		it->second = nullptr;
		mResources.erase(it);
	}
}

// Set current render
void ResourceManager::SetCurrentRender(IRender* render)
{
	mCurrentRender = render;
}

void* ResourceManager::GetResourceByName(const char* localName)
{
	auto it = mResources.find(localName);
	if (it != mResources.end())
		return it->second;

	return nullptr;
}

// Export 
extern "C"
{
	__declspec(dllexport) ResourceManager* CreateResourceManager()
	{
		return new ResourceManager();
	}
}