/*

	Copyright 2026 Sergey Naumenkov

	File: RenderD3D11.h
	Description: Renderer based on the DirectX 11
	Note: *null*

	Date: 08/02/2026

*/

#ifdef USE_D3D11_RENDERER
#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")

#include "include\IRender.h"
using namespace SilexUIRenderer;

#include <vector>

#include "D3D11Shaders.h"
#include "Vertex.h"

class RenderD3D11 : public IRender
{
public:
	RenderD3D11();
	~RenderD3D11();


	// Initialize DirectX 11
	bool Initialize(void* wnd, float initWidth, float initHeight);

	// Clear frame 
	void StartRender();

	// Update shaders,buffers, and release on the screen
	void RenderGeometry();

	// Present all content in window
	void EndRender();

	// Interfaces from IRender
	void DrawFilledRect(float x, float y, float width, float height, unsigned long color) override;
	void DrawOutlineRect(float x, float y, float width, float height, unsigned long color) override;

protected:

	// Create devices for rendering
	bool CreateD3DDevices();

	// Create swapchain
	bool CreateSwapChain();

	// Update viewport
	void UpdateViewport(float width, float height);

	// Create buffers for rendering
	bool CreateBuffers();

	// Create RTV
	bool CreateRenderTargetView();

	// Update vertex and index buffers
	void UpdateVertexAndIndexBuffers();

private:

	float mViewportWidth;
	float mViewportHeight;
	void* mCurrentRenderWindow;


	// Devices
	ID3D11Device* mRenderDevice;
	ID3D11DeviceContext* mRenderDeviceContext;

	// RTV
	ID3D11RenderTargetView* mRenderTargetView;

	//DXGI
	IDXGISwapChain* mSwapChain;

	// Vertex buffer
	ID3D11Buffer* mRenderVertexBuffer;

	// Index Buffer
	ID3D11Buffer* mRenderIndexBuffer;

	// Shader manager
	D3D11ShaderManager* mShaderManager;

	std::vector<Vertex> mColoredGeometry;
	std::vector<UINT> mColoredGeometryIndices;
};
#endif