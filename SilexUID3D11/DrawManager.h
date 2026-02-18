#pragma once

#include <d3d11_1.h>
#include "Vertex.h"

class DrawManager
{
public:
	DrawManager();
	~DrawManager();

	// Initialize 
	bool Initialize(ID3D11Device1* device, ID3D11DeviceContext1* context);

	// Get total vertices count
	const int GetTotalVerticesCount();

	// Get first vertex
	const int GetFirstVertex();

	// Accumulate counters
	void AccumulateCounters();

	// Check overflow
	bool IsOverflow();

	// Reset counters
	void ResetCounters();

	// Force nullptr for Vertex data
	//void ForceResetData();

	// Lock buffer
	void LockBuffer();

	// Unlock bufer
	void UnlockBuffer();

	// Add color vertex
	void AddColorVertex(float x, float y, unsigned long color);

	// Add textured vertex
	void AddTextureVertex(float x, float y, float u, float v, unsigned long color);

	// Get vertex buffer
	ID3D11Buffer* GetVertexBuffer();

	// Get index buffer
	ID3D11Buffer* GetIndexBuffer();

private:
	ID3D11Buffer* mVertexBuffer;
	ID3D11Buffer* mIndexBuffer;

	ID3D11Device1* mRenderDevice;
	ID3D11DeviceContext1* mRenderDeviceContext;

	// First vertex 
	int mFirstVertex;

	// Total count of vertices
	int mTotalVerticesCount;

	// Mapped vertex data
	Vertex* mCurrentVertexData;

	// flag for locking the buffer
	bool mIsBufferLocked;
};