#pragma once

#include "IRender.h"

enum class ResourceType
{
	Unknown,
	Image,
	Font,
	Shader,
	Sound
};

class Resource
{
public:
	Resource(const char* resourceName, ResourceType resType)
	{
		mResourceName = resourceName;
		mResourceType = resType;
	}
	~Resource()
	{
			
	}

	// Get resource name
	const char* GetName()
	{
		return mResourceName;
	}

	// Get resource type
	ResourceType GetResourceType()
	{
		return mResourceType;
	}

private:
	const char* mResourceName;
	ResourceType mResourceType;
};

class ImageResource : public Resource
{
public:
	ImageResource(const char* name, int width, int height, int channels, int textureIndex) : Resource(name, ResourceType::Image)
	{
		mImageWidth = width;
		mImageHeight = height;
		mImageChannels = channels;
		mRenderImageIndex = textureIndex;
	}

	int mImageWidth;
	int mImageHeight;
	int mImageChannels;
	int mRenderImageIndex;
};

class FontResource : public Resource
{
public:
	FontResource(const char* name,FontData* font, float requestSize, int textureIndex) : Resource(name, ResourceType::Font)
	{
		mRequestSize = requestSize;
		mTextureIndex = textureIndex;
		mFontData = font;
	}

	float mRequestSize;
	int mTextureIndex;
	FontData* mFontData;
};

class IResourceManager
{
public:

	// Load font from .ttf file
	virtual FontResource* LoadFontFromFile(const char* localName, const char* filePath, float requestSize) = 0;

	// Load image from file
	virtual ImageResource* LoadImageFromFile(const char* localName, const char* filePath) = 0;

	// Unload resource
	virtual void UnloadResource(const char* localName) = 0;
	virtual void UnloadResource(Resource* resource) = 0;

	// Set current render
	virtual void SetCurrentRender(IRender* render) = 0;

	// Get Resource 
	virtual void* GetResourceByName(const char* localName) = 0;

};

#define IResourceManager_Version "SilexCore_ResourceManager_"