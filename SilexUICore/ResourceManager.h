#pragma once

#include <map>
#include "IResourceManager.h"

class ResourceManager : IResourceManager
{
public:
	ResourceManager();
	~ResourceManager();

	// Load font from .ttf file
	FontResource* LoadFontFromFile(const char* localName, const char* filePath, float requestSize) override;

	// Load image from file
	ImageResource* LoadImageFromFile(const char* localName, const char* filePath) override;

	// Unload resource
	void UnloadResource(const char* localName) override;
	void UnloadResource(Resource* resource) override;

	// Set current render
	void SetCurrentRender(IRender* render) override;

	// Get Resource 
	void* GetResourceByName(const char* localName) override;

protected:



private:
	IRender* mCurrentRender;
	std::map<const char*, Resource*> mResources;
};