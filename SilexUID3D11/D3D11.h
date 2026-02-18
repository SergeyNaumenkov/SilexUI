#pragma once

#include <d3d11_1.h>
#include <vector>

#include "IRender.h"
#include "Vertex.h"
#include "VertexBuffer.h"

#include "ShaderManager.h"
#include "DrawManager.h"

typedef int TextureIndex;

class DirectX11Render : public IRender
{
public:
	DirectX11Render();
	~DirectX11Render() override;

	// Initialize Render
	bool Initialize(void* wnd, float initWidth, float initHeight) override;
	void Shutdown() override; // Shutdown render

	// Start frame
	void StartRender() override;
	void EndRender() override; // End Frame

	// Create Texture from memory ( Resource manager send image buffer into this function )
	int CreateImageFromMemory(unsigned char* buffer, int width, int height, int channels) override;
	void SetImage(int index) override; // Set current image by id

	// Draw Filled Rect
	void AddFilledRect(float x, float y, float width, float height, unsigned long color) override;
	void AddTriangle(float x, float y, float width, float height, unsigned long color) override;
	void AddTexturedRect(float x, float y, float width, float height, unsigned long color) override; // Draw textured rect
	void AddOutlineRect(float x, float y, float width, float height, unsigned long color) override; // Draw outline rect
	void AddText(const char* text, float x, float y, unsigned long color, FontData*& font) override; // Draw Text

	// Create font from memory
	int CreateFontTextureFromMemory(unsigned char* buffer, int atlasWidth, int atlasHeight) override;
protected:

	// Initialize render
	bool InternalInitialize();

	// Initialize D3D11
	bool InitializeDevices(ID3D11Device*& d, ID3D11DeviceContext*& dc);

	// Initialize Factory, device1 etc
	bool FactorySetting(ID3D11Device* device, IDXGIFactory2*& factory2);

	// Initialize Swap chain
	bool InitializeSwapChain();

	// Update viewport
	void UpdateViewport(float newWidth, float newHeight);

	// Force draw data
	void ForceDraw();

	// Prepare buffer based on image channels
	unsigned char* PrepareImageBuffer(unsigned char* originalBuffer,int imageWidth,int imageHeight, int numberOfChannels);

	// Add texture rect with custom UV
	void AddTexturedRectUV(float x, float y, float width, float height,float u1,float v1, float u2,float v2, unsigned long color);

private:

	float mViewportWidth;
	float mViewportHeight;
	void* mCurrentRenderWindow;

	std::map<TextureIndex, ID3D11ShaderResourceView*> mLoadedTextures;

	bool mLastPassColored;

	ID3D11Device1* mRenderDevice;
	ID3D11DeviceContext1* mRenderDeviceContext;
	IDXGIFactory2* mDXGIFactoryL2;
	IDXGISwapChain1* mSwapChain;
	ID3D11RenderTargetView* mRenderTargetView;
	ID3D11ShaderResourceView* mCurrentTexture;
	ID3D11ShaderResourceView* mOldCurrentTexture;
	ID3D11BlendState* mBlendState;

	ShaderManager* mShaderManager;
	DrawManager* mDrawManager;
};