#pragma once

#include <vector>
#include "FontData.h"
#include "IRender.h"

class TTFFontLoader
{
public:
	TTFFontLoader(IRender* render);
	~TTFFontLoader();

	// Load from file
	FontData* LoadFromFile(const char* filePath, float requestSize);

protected:

	// Create TTF from memory
	int ParseTTFFromMemory(FontData*& data, std::vector<unsigned char> buffer, float requestSize);

	// Create render buffer
	std::vector<unsigned char> CreateRenderBuffer(std::vector<FontCharRenderInfo>& data, int atlasWidth, int atlasHeight);

private:
	IRender* mCurrentRender;
};