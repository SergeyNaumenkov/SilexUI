/*

	Copyright 2026 Sergey Naumenkov

	File: VertexBufferBuilder.h
	Description: Shared vertex buffer builder

	Date: 16/02/2026

*/

#pragma once

#include <vector>
#include "Vertex.h"

class VertexBufferBuilder
{
public:
	VertexBufferBuilder();

	// Lock buffer
	void Lock();

	// Unlock buffer
	void Unlock();

	// Add vertex position
	void AddPositionFloat3(Float3 position);

	// Add vertex uv
	void AddUVFloat2(Float2 uv);

	// Add vertex color
	void AddColor(unsigned long color);

	// Add texture index
	void AddTextureIndex(int index);

	// Get texture indices
	std::vector<int>& GetTextureIndices();

	// Get position
	std::vector<Float3>& GetVertexPositionFloat3();

	// Get uv
	std::vector<Float2>& GetVertexUV();

	// Get color
	std::vector<unsigned long>& GetVertexColor();

	// Get max buffer size
	int GetMaxBufferSize();

	// Prepare buffers
	bool Prepare();

protected:

	// Clear buffer data
	void Reset();

private:
	std::vector<Float3> mVertexPositionFloat3;
	std::vector<Float2> mVertexUV;
	std::vector<unsigned long> mVertexColor;
	std::vector<int> mTextureIndices;

	int mVertexMaxSize;
};

/*
	Constructor
*/
inline VertexBufferBuilder::VertexBufferBuilder()
{
	mVertexMaxSize = 2048;
}

/*
	Prepare buffers
*/
inline bool VertexBufferBuilder::Prepare()
{
	mVertexPositionFloat3.resize(mVertexMaxSize);
	mVertexUV.resize(mVertexMaxSize);
	mVertexColor.resize(mVertexMaxSize);
	mTextureIndices.resize(mVertexMaxSize / 6);

	return true;
}

/*
	Lock buffer
*/
inline void VertexBufferBuilder::Lock()
{
	// Clears buffer data for new mesh
	Reset();
}

/*
	Unlock buffer
*/
inline void VertexBufferBuilder::Unlock()
{

}

/*
	Add vertex position float 2
*/
inline void VertexBufferBuilder::AddPositionFloat3(Float3 position)
{
	mVertexPositionFloat3.push_back(position);
}

/*
	Add vertex uv
*/
inline void VertexBufferBuilder::AddUVFloat2(Float2 uv)
{
	mVertexUV.push_back(uv);
}

/*
	Add vertex color
*/
inline void VertexBufferBuilder::AddColor(unsigned long color)
{
	mVertexColor.push_back(color);
}

// Add texture index
inline void VertexBufferBuilder::AddTextureIndex(int index)
{
	mTextureIndices.push_back(index);
}

// Get texture indices
inline std::vector<int>& VertexBufferBuilder::GetTextureIndices()
{
	return mTextureIndices;
}

/*
	Get vertex 3D position
*/
inline std::vector<Float3>& VertexBufferBuilder::GetVertexPositionFloat3()
{
	return mVertexPositionFloat3;
}

/*
	Get uv
*/
inline std::vector<Float2>& VertexBufferBuilder::GetVertexUV()
{
	return mVertexUV;
}

/*
	Get color
*/
inline std::vector<unsigned long>& VertexBufferBuilder::GetVertexColor()
{
	return mVertexColor;
}

/*
	Get max buffer size
*/
inline int VertexBufferBuilder::GetMaxBufferSize()
{
	return mVertexMaxSize;
}

/*
	Clear buffer data
*/
inline void VertexBufferBuilder::Reset()
{
	mVertexPositionFloat3.clear();
	mVertexUV.clear();
	mVertexColor.clear();
	mTextureIndices.clear();
}