/*

	Copyright 2026 Sergey Naumenkov

	File: RenderD3D11.cpp
	Description: Renderer based on the DirectX 11
	Note: *null*

	Date: 08/02/2026

*/

#ifdef USE_D3D11_RENDERER
#include <iostream>

#include "RenderD3D11.h"

// Max vertices per buffer
constexpr int MaxVerticesPerBuffer = 10024;
constexpr int MaxIndicesPerBuffer = 10024 / 6;

template<typename T>
inline void SafeRelease(T*& ptr) {
	if (ptr) {
		ptr->Release();
		ptr = nullptr;
	}
}

template<typename T>
inline void SafeFree(T*& ptr) {
	if (ptr) {
		delete ptr;
		ptr = nullptr;
	}
}

RenderD3D11::RenderD3D11()
{
	mCurrentRenderWindow = nullptr;
	mViewportHeight = mViewportWidth = 0;

	mRenderDevice = nullptr;
	mRenderDeviceContext = nullptr;
	mSwapChain = nullptr;
	mRenderVertexBuffer = nullptr;
	mRenderIndexBuffer = nullptr;
	mRenderTargetView = nullptr;

	mShaderManager = nullptr;
}

RenderD3D11::~RenderD3D11()
{
	SafeRelease(mRenderDevice);
	SafeRelease(mRenderDeviceContext);
	SafeRelease(mSwapChain);
	SafeRelease(mRenderTargetView);

	SafeRelease(mRenderVertexBuffer);
	SafeRelease(mRenderIndexBuffer);

	SafeFree(mShaderManager);
}

/// <summary>
/// Initialize DirectX 11
/// </summary>
/// <param name="wnd">Window for rendering</param>
/// <param name="initWidth">Window width</param>
/// <param name="initHeight">Window height</param>
/// <returns>if all created - true otherwise false</returns>
bool RenderD3D11::Initialize(void* wnd, float initWidth, float initHeight)
{
	// Save viewport sizes
	mViewportWidth = initWidth;
	mViewportHeight = initHeight;

	// Save current window
	mCurrentRenderWindow = wnd;

	if (!CreateD3DDevices())
		return false;

	if (!CreateSwapChain())
		return false;

	if (!CreateRenderTargetView())
		return false;

	if (!CreateBuffers())
		return false;

	// Load defaults shaders
	mShaderManager = new D3D11ShaderManager(mRenderDevice, mRenderDeviceContext);
	if (!mShaderManager->LoadDefaultShaders(mViewportWidth, mViewportHeight))
		return false;

	// Update viewport
	UpdateViewport(mViewportWidth, mViewportHeight);


	return true;
}

/// <summary>
/// Create devices for rendering
/// </summary>
/// <returns>true - if all created or false - if not created</returns>
bool RenderD3D11::CreateD3DDevices()
{
	// In future I think need uses 11_1
	D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };

	int creationFlags = 0;
#ifdef _DEBUG
	creationFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	// Create device
	auto res = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE,
		nullptr, creationFlags,
		featureLevels, 1, D3D11_SDK_VERSION,
		&mRenderDevice,
		nullptr, &mRenderDeviceContext);

	if (FAILED(res))
	{
		printf("Failed create DirectX 11 devices!\n");
		return false;
	}

	return true;
}

/// <summary>
/// Create swapchain
/// </summary>
/// <returns>true - if all created or false - if not created</returns>
bool RenderD3D11::CreateSwapChain()
{
	// Create device and swapchain
	DXGI_SWAP_CHAIN_DESC swapDesc = {};
	swapDesc.BufferCount = 2; // double buffering 
	swapDesc.BufferDesc.Width = (int)mViewportWidth;
	swapDesc.BufferDesc.Height = (int)mViewportHeight;
	swapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapDesc.BufferDesc.RefreshRate.Denominator = 1;
	swapDesc.BufferDesc.RefreshRate.Numerator = 0;
	swapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapDesc.OutputWindow = (HWND)mCurrentRenderWindow;
	swapDesc.SampleDesc.Count = 1;
	swapDesc.SampleDesc.Quality = 0;
	swapDesc.Windowed = true;
	swapDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	// Get Factories
	IDXGIFactory* dxgiFactory = nullptr;
	IDXGIDevice* dxgiDevice = nullptr;

	mRenderDevice->QueryInterface(__uuidof(IDXGIDevice), (void**)&dxgiDevice);
	IDXGIAdapter* adapter = nullptr;
	dxgiDevice->GetAdapter(&adapter);
	adapter->GetParent(__uuidof(IDXGIFactory), (void**)&dxgiFactory);

	// Create swapchain
	auto res = dxgiFactory->CreateSwapChain(mRenderDevice, &swapDesc, &mSwapChain);
	if (FAILED(res))
	{
		printf("Failed create DirectX 11 SwapChain!\n");
		return false;
	}

	return true;
}

/// <summary>
/// Update viewport
/// </summary>
/// <param name="width">new width</param>
/// <param name="height">new height</param>
void RenderD3D11::UpdateViewport(float width, float height)
{
	D3D11_VIEWPORT vp = {};
	vp.Width = width;
	vp.Height = height;
	vp.MinDepth = 0.0f;
	vp.MaxDepth = 1.0f;
	vp.TopLeftX = 0.0f;
	vp.TopLeftY = 0.0f;

	mRenderDeviceContext->RSSetViewports(1, &vp);
}

/// <summary>
/// Create buffers for rendering
/// </summary>
/// <returns>true - if all created or false - if not created</returns>
bool RenderD3D11::CreateBuffers()
{
	// Create dynamic vertex buffer
	D3D11_BUFFER_DESC vertexBuffer = {};
	vertexBuffer.ByteWidth = sizeof(Vertex) * MaxVerticesPerBuffer;
	vertexBuffer.Usage = D3D11_USAGE_DYNAMIC;
	vertexBuffer.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexBuffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	auto hr = mRenderDevice->CreateBuffer(&vertexBuffer, nullptr, &mRenderVertexBuffer);
	if (FAILED(hr))
	{
		printf("Failed create Vertex Buffer\n");
		return false;
	}

	// Create dynamic index buffer
	D3D11_BUFFER_DESC indexBuffer = {};
	indexBuffer.ByteWidth = sizeof(UINT) * MaxIndicesPerBuffer;
	indexBuffer.Usage = D3D11_USAGE_DYNAMIC;
	indexBuffer.BindFlags = D3D11_BIND_INDEX_BUFFER;
	indexBuffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	hr = mRenderDevice->CreateBuffer(&indexBuffer, nullptr, &mRenderIndexBuffer);
	if (FAILED(hr))
	{
		printf("Failed create Index Buffer\n");
		return false;
	}

	return true;
}

/// <summary>
/// Create RTV
/// </summary>
/// <returns>true - if all created or false - if not created</returns>
bool RenderD3D11::CreateRenderTargetView()
{
	// Get backbuffer
	ID3D11Texture2D* backBuffer = nullptr;
	auto res = mSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
	if (FAILED(res))
	{
		printf("Failed get backbuffer!\n");
		return false;
	}

	res = mRenderDevice->CreateRenderTargetView(backBuffer, nullptr, &mRenderTargetView);
	if (FAILED(res))
	{
		printf("Failed create Render Target View!\n");
		return false;
	}

	// Release
	backBuffer->Release();

	return true;
}

/// <summary>
/// Update vertex and index buffers
/// </summary>
/// <param name="totalVertices">Total vertices count for this render pass</param>
/// <param name="vData">Vertices data</param>
/// <param name="totalIndices">Total indices count for this render pass</param>
/// <param name="indicesData">Indices data</param>
void RenderD3D11::UpdateVertexAndIndexBuffers()
{
	UINT offset = 0;
	UINT stride = sizeof(Vertex);

	int totalVertices = mColoredGeometry.size() * sizeof(Vertex);
	int totalIndices = mColoredGeometryIndices.size() * sizeof(UINT);

	// Update vertex buffer
	D3D11_MAPPED_SUBRESOURCE mapped;
	mRenderDeviceContext->Map(mRenderVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	memcpy(mapped.pData, mColoredGeometry.data(), totalVertices);
	mRenderDeviceContext->Unmap(mRenderVertexBuffer, 0);

	// Update index buffer
	mRenderDeviceContext->Map(mRenderIndexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	memcpy(mapped.pData, mColoredGeometryIndices.data(), totalIndices);
	mRenderDeviceContext->Unmap(mRenderIndexBuffer, 0);

	// Insert vertex buffer in pipeline
	mRenderDeviceContext->IASetVertexBuffers(0, 1, &mRenderVertexBuffer, &stride, &offset);

	// Insert index buffer in pipeline
	mRenderDeviceContext->IASetIndexBuffer(mRenderIndexBuffer, DXGI_FORMAT_R32_UINT, 0);
}

/// <summary>
/// Clear frame 
/// </summary>
void RenderD3D11::StartRender()
{
	// Clear screen
	float clearColor[4] = { 0.0f, 0.0f,0.0f, 1.0f };
	mRenderDeviceContext->ClearRenderTargetView(mRenderTargetView, clearColor);
	mRenderDeviceContext->OMSetRenderTargets(1, &mRenderTargetView, nullptr);

	// Set shaders
	mShaderManager->UpdateProjectionMatrix();
	mShaderManager->SetShaders();
}

/// <summary>
/// Update shaders,buffers, and release on the screen
/// </summary>
void RenderD3D11::RenderGeometry()
{
	// Draw colored rects
	if (mColoredGeometry.size() > 0)
	{
		// Update buffers
		UpdateVertexAndIndexBuffers();

		int totalVerticesForDraw = mColoredGeometryIndices.size();
		mRenderDeviceContext->DrawIndexed(totalVerticesForDraw, 0, 0);
	}

	// Clear vector for next render pass
	if (mColoredGeometry.size() > 0)
	{
		mColoredGeometry.clear();
		mColoredGeometryIndices.clear();
	}
}

/// <summary>
/// Present all content in window
/// </summary>
void RenderD3D11::EndRender()
{
	RenderGeometry();

	// Present frame
	mSwapChain->Present(0, 0);
}

void RenderD3D11::DrawFilledRect(float x, float y, float width, float height, unsigned long color)
{
	float x1 = x;
	float y1 = y;
	float x2 = x + width;
	float y2 = y + height;

	// Make quad
	Vertex vertices[] = {
		{ Float3(x1, y1, 0), Float2(0,0), color},
		{ Float3(x2, y1, 0), Float2(1,0), color},
		{ Float3(x1, y2, 0), Float2(0,1), color},
		{ Float3(x2, y2, 0), Float2(1,1), color},
	};

	for (auto& v : vertices)
	{
		mColoredGeometry.push_back(v);
	}

	// generate indices
	mColoredGeometryIndices.push_back(0);
	mColoredGeometryIndices.push_back(1);
	mColoredGeometryIndices.push_back(2);

	mColoredGeometryIndices.push_back(2);
	mColoredGeometryIndices.push_back(1);
	mColoredGeometryIndices.push_back(3);
}

void RenderD3D11::DrawOutlineRect(float x, float y, float width, float height, unsigned long color)
{

}

#endif