// include stb true type for loading a fonts
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
#include <iostream>

#include "TTFFontLoader.h"

TTFFontLoader::TTFFontLoader(IRender* render)
{
	mCurrentRender = render;
}

TTFFontLoader::~TTFFontLoader()
{

}

// Load from file
FontData* TTFFontLoader::LoadFromFile(const char* filePath, float requestSize)
{
	FontData* fontData = new FontData();
	std::vector<unsigned char> fileBuffer;

	// Load file
	FILE* file = nullptr;
	fopen_s(&file, filePath, "rb");
	if (!file)
	{
		printf("Failed open <%s>!\n", filePath);
		return nullptr;
	}

	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	fseek(file, 0, SEEK_SET);

	// Read font file
	fileBuffer.resize(fileSize);
	fread(fileBuffer.data(), 1, fileSize, file);
	fclose(file);

	// Create
	if (ParseTTFFromMemory(fontData, fileBuffer, requestSize) == -1)
		return nullptr;


	fontData->isLoaded = true;
	return fontData;
}

// Create TTF from memory
int TTFFontLoader::ParseTTFFromMemory(FontData*& data, std::vector<unsigned char> buffer, float requestSize)
{
	if (buffer.size() == 0)
	{
		printf("Font buffer is 0!\n");
		return false;
	}

	FontCharRenderInfo fontCharRenderInfo = {};
	std::vector<FontCharRenderInfo> fontRenderData;

	// Init stb
	stbtt_fontinfo stbFontInfo = {};
	int res = stbtt_InitFont(&stbFontInfo, buffer.data(), 0);
	if (!res)
	{
		printf("Failed intialize STB TRUE TYPE!\n");
		return -1;
	}

	// Get font scale
	auto fontScale = stbtt_ScaleForPixelHeight(&stbFontInfo, requestSize);

	// Parse
	int charWidth = 0;
	int charHeight = 0;
	int xOffset = 0;
	int yOffset = 0;

	int currentX = 1;
	int currentY = 1;
	int maxRowHeight = 0;

	for (int ch = 32; ch < 128; ch++)
	{
		// Get codepoint 
		auto bitmapBuffer = stbtt_GetCodepointSDF(&stbFontInfo,
			fontScale,
			ch,
			0, // padding
			128,
			90.f,
			&charWidth,
			&charHeight,
			&xOffset,
			&yOffset);

		// if bitmap is null - char is not have a data
		if (!bitmapBuffer)
		{
			GlyphData empty = {};

			// Get codepoint metrics
			int advanced = 0;
			stbtt_GetCodepointHMetrics(&stbFontInfo, ch, &advanced, nullptr);

			empty.advanced = static_cast<float>(advanced * fontScale);
			// Save
			data->mGlyphs[ch] = empty;
		}

		if (currentX + charWidth + 1 >= 1024) {
			currentX = 1;
			currentY += maxRowHeight + 1;
			maxRowHeight = 0;
		}

		// Copy to render buffer
		int paddingX = currentX + 1;
		int paddingY = currentY + 1;
		fontCharRenderInfo.atlasPaddingX = paddingX;
		fontCharRenderInfo.atlasPaddingY = paddingY;
		fontCharRenderInfo.charWidth = charWidth;
		fontCharRenderInfo.charHeight = charHeight;
		fontCharRenderInfo.charBitmapData = bitmapBuffer;
		fontRenderData.push_back(fontCharRenderInfo);

		GlyphData glyph = {};
		glyph.width = static_cast<float>(charWidth);
		glyph.height = static_cast<float>(charHeight);
		glyph.bearingX = static_cast<float>(xOffset);
		glyph.bearingY = -static_cast<float>(yOffset);

		int advanced = 0;
		stbtt_GetCodepointHMetrics(&stbFontInfo, ch, &advanced, nullptr);
		glyph.advanced = static_cast<float>(advanced * fontScale);

		// Save
		data->mGlyphs[ch] = glyph;

		currentX += charWidth + 2;

		maxRowHeight = std::max(maxRowHeight, charHeight);
	}

	// Create buffer
	auto renderBuffer = CreateRenderBuffer(fontRenderData, 1024, 1024);

	// Create render texture
	auto texIndex = mCurrentRender->CreateFontTextureFromMemory(renderBuffer.data(), 1024, 1024);
	data->textureIndex = texIndex;

	// Prepare data
	// Copy uv
	int index = 0;
	for (auto& glyphs : data->mGlyphs)
	{
		glyphs.second.u0 = fontRenderData[index].u0;
		glyphs.second.v0 = fontRenderData[index].v0;
		glyphs.second.u1 = fontRenderData[index].u1;
		glyphs.second.v1 = fontRenderData[index].v1;

		// Free bitmap from stb
		stbtt_FreeBitmap(fontRenderData[index].charBitmapData, nullptr);

		index++;
	}

	// Free 
	fontRenderData.clear();
	renderBuffer.clear();

	return texIndex;
}

// Create render buffer
std::vector<unsigned char> TTFFontLoader::CreateRenderBuffer(std::vector<FontCharRenderInfo>& data, int atlasWidth, int atlasHeight)
{
	std::vector<unsigned char> renderBuffer;
	renderBuffer.assign(atlasWidth * atlasHeight, 0);

	// parse
	for (auto& ch : data)
	{
		for (int y = 0; y < ch.charHeight; y++)
		{
			for (int x = 0; x < ch.charWidth; x++)
			{
				int atlasIdx = ((ch.atlasPaddingY + y) * atlasWidth) + (ch.atlasPaddingX + x);
				int bitmapIdx = y * ch.charWidth + x;

				auto bufValue = ch.charBitmapData[y * ch.charWidth + x];
				renderBuffer[atlasIdx] = bufValue;
			}
		}

		// Calculate UV
		ch.u0 = (float)(ch.atlasPaddingX) / atlasWidth;
		ch.v0 = (float)(ch.atlasPaddingY) / atlasHeight;
		ch.u1 = (float)(ch.atlasPaddingX + ch.charWidth) / atlasWidth;
		ch.v1 = (float)(ch.atlasPaddingY + ch.charHeight) / atlasHeight;
	}

	return renderBuffer;
}
