#include "D3D11.h"

template<typename Object>
void SafeRelease(Object obj)
{
	if (obj)
	{
		obj->Release();
		obj = nullptr;
	}
}

int gTotalDrawCalls = 0;
int gTotalMaterialSwitches = 0;
DirectX11Render::DirectX11Render()
{
	mRenderDevice = nullptr;
	mRenderDeviceContext = nullptr;
	mDXGIFactoryL2 = nullptr;
	mSwapChain = nullptr;
	mRenderTargetView = nullptr;
	mBlendState = nullptr;

	mShaderManager = nullptr;
	mDrawManager = nullptr;

	mViewportWidth = mViewportHeight = 0.0f;
	mCurrentRenderWindow = nullptr;

	mLastPassColored = true;
}

DirectX11Render::~DirectX11Render()
{
	SafeRelease(mRenderDevice);
	SafeRelease(mRenderDeviceContext);
	SafeRelease(mDXGIFactoryL2);
	SafeRelease(mSwapChain);
	SafeRelease(mRenderTargetView);
	SafeRelease(mBlendState);

	delete mShaderManager;
	mShaderManager = nullptr;

	delete mDrawManager;
	mDrawManager = nullptr;
}

// Initialize DirectX 11
bool DirectX11Render::Initialize(void* wnd, float initWidth, float initHeight)
{
	RECT clientRect;
	GetClientRect((HWND)wnd, &clientRect);
	mViewportWidth = (float)clientRect.right;
	mViewportHeight = (float)clientRect.bottom;

	// Save current window
	mCurrentRenderWindow = wnd;

	if (!InternalInitialize())
		return false;

	// Initialize shader manager
	mShaderManager = new ShaderManager(mRenderDevice, mRenderDeviceContext);
	if (!mShaderManager->InitializeShaders())
		return false;

	// Initialize manager
	mDrawManager = new DrawManager();
	if (!mDrawManager->Initialize(mRenderDevice, mRenderDeviceContext))
		return false;

	return true;
}

// Shutdown render
void DirectX11Render::Shutdown()
{
}

// Clear frame 
void DirectX11Render::StartRender()
{
	float clr[4] = { 0.f / 255.f,0.f / 255.f,0.f / 255.f,1.f };
	mRenderDeviceContext->ClearRenderTargetView(mRenderTargetView, clr);
	mRenderDeviceContext->OMSetRenderTargets(1, &mRenderTargetView, 0);

	// Update constant buffer
	mShaderManager->UpdateConstantBuffer(mViewportWidth, mViewportHeight);
	mDrawManager->LockBuffer();
}

// Present all content in window
void DirectX11Render::EndRender()
{
	mDrawManager->UnlockBuffer();
	ForceDraw();

	DXGI_PRESENT_PARAMETERS params = { };
	//printf("Total draw calls: %i\n", gTotalDrawCalls);
	//printf("Total texture swicth: %i\n", gTotalMaterialSwitches);
	gTotalDrawCalls = 0;
	gTotalMaterialSwitches = 0;
	//mSwapChain->Present1(0, DXGI_PRESENT_DO_NOT_WAIT, &params);
	mSwapChain->Present1(1, 0, &params);
}

void DirectX11Render::AddFilledRect(float x, float y, float width, float height, unsigned long color)
{
	if (!mLastPassColored)
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();

		mLastPassColored = true;
	}

	if (mDrawManager->IsOverflow())
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
	}

	mShaderManager->InsertShaderData(ShaderType::Colored);
	mDrawManager->AddColorVertex(x, y, color);
	mDrawManager->AddColorVertex(x + width, y, color);
	mDrawManager->AddColorVertex(x + width, y + height, color);
	mDrawManager->AddColorVertex(x, y + height, color);
}

void DirectX11Render::AddTriangle(float x, float y, float width, float height, unsigned long color)
{
	if (!mLastPassColored)
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
		mLastPassColored = true;
	}

	if (mDrawManager->IsOverflow())
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
	}

	mShaderManager->InsertShaderData(ShaderType::Colored);

	float size = 100.0f;
	float third = size / 3.0f;
	float bx = x + third;
	float by = y + size - third * 0.5f;

	// Точки галочки
	float p1x = bx - third;
	float p1y = by - third;
	float p2x = bx;
	float p2y = by;
	float p3x = bx + third * 2.0f;
	float p3y = by - third * 2.0f;

	float halfThick = 2.f * 0.5f;

	// Функция для добавления сегмента линии как двух треугольников
	auto addLineSegment = [&](float x1, float y1, float x2, float y2) {
		// Вектор направления
		float dx = x2 - x1;
		float dy = y2 - y1;
		float len = sqrt(dx * dx + dy * dy);
		if (len < 0.001f) return;

		dx /= len;
		dy /= len;

		// Перпендикуляр
		float perpX = -dy;
		float perpY = dx;

		// 4 угла прямоугольника
		float x1a = x1 + perpX * halfThick;
		float y1a = y1 + perpY * halfThick;
		float x1b = x1 - perpX * halfThick;
		float y1b = y1 - perpY * halfThick;

		float x2a = x2 + perpX * halfThick;
		float y2a = y2 + perpY * halfThick;
		float x2b = x2 - perpX * halfThick;
		float y2b = y2 - perpY * halfThick;

		// 1-й треугольник
		mDrawManager->AddColorVertex(x1a, y1a, color);
		mDrawManager->AddColorVertex(x2a, y2a, color);
		mDrawManager->AddColorVertex(x1b, y1b, color);

		// 2-й треугольник
		mDrawManager->AddColorVertex(x1b, y1b, color);
		mDrawManager->AddColorVertex(x2a, y2a, color);
		mDrawManager->AddColorVertex(x2b, y2b, color);
		};

	// Рисуем два сегмента галочки
	addLineSegment(p1x, p1y, p2x, p2y);
	addLineSegment(p2x, p2y, p3x, p3y);
}

// Draw textured rect
void DirectX11Render::AddTexturedRect(float x, float y, float width, float height, unsigned long color)
{
	if (mLastPassColored)
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();

		mLastPassColored = false;
	}

	if (mDrawManager->IsOverflow())
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
	}

	mRenderDeviceContext->PSSetShaderResources(0, 1, &mCurrentTexture);
	mShaderManager->InsertShaderData(ShaderType::Textured);

	mDrawManager->AddTextureVertex(x, y, 0, 0, color);
	mDrawManager->AddTextureVertex(x + width, y, 1, 0, color);
	mDrawManager->AddTextureVertex(x + width, y + height, 1, 1, color);
	mDrawManager->AddTextureVertex(x, y + height, 0, 1, color);
}

// Draw outline rect
void DirectX11Render::AddOutlineRect(float x, float y, float width, float height, unsigned long color)
{
	// top
	AddFilledRect(x, y, width, 1, color);

	// left
	AddFilledRect(x, y, 1, height, color);

	// bottom
	AddFilledRect(x, y + height, width + 1, 1, color);

	// right
	AddFilledRect(x + width, y, 1, height + 1, color);
}

// Create font from memory
int DirectX11Render::CreateFontTextureFromMemory(unsigned char* buffer, int atlasWidth, int atlasHeight)
{
	std::vector<unsigned char> rgbaData(atlasWidth * atlasHeight * 4);

	for (int i = 0; i < atlasWidth * atlasHeight; i++) {
		rgbaData[i * 4] = 255;     // R
		rgbaData[i * 4 + 1] = 255; // G
		rgbaData[i * 4 + 2] = 255; // B
		rgbaData[i * 4 + 3] = buffer[i]; // A (alpha из grayscale)
	}

	// Создаем текстуру
	D3D11_TEXTURE2D_DESC texDesc = {};
	texDesc.Width = atlasWidth;
	texDesc.Height = atlasHeight;
	texDesc.MipLevels = 1;
	texDesc.ArraySize = 1;
	texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	texDesc.SampleDesc.Count = 1;
	texDesc.Usage = D3D11_USAGE_DEFAULT;
	texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = rgbaData.data();
	initData.SysMemPitch = atlasWidth * 4;


	ID3D11Texture2D* mTexture = nullptr;
	HRESULT hr = mRenderDevice->CreateTexture2D(&texDesc, &initData, &mTexture);
	if (FAILED(hr)) {
		MessageBoxA(NULL, "Failed to create font texture", "Error", MB_OK);
		return -1;
	}

	// Создаём SRV
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = texDesc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;

	ID3D11ShaderResourceView* newSRV = nullptr;
	hr = mRenderDevice->CreateShaderResourceView(mTexture, &srvDesc, &newSRV);

	int totalSRV = mLoadedTextures.size() == 0 ? 0 : mLoadedTextures.size();
	mLoadedTextures[totalSRV] = newSRV;

	return totalSRV;
}

// Initialize render
bool DirectX11Render::InternalInitialize()
{
	ID3D11Device* device = nullptr;
	ID3D11DeviceContext* context = nullptr;
	if (!InitializeDevices(device, context))
		return false;

	if (!FactorySetting(device, mDXGIFactoryL2))
		return false;

	if (!InitializeSwapChain())
		return false;

	// Create RTV
	ID3D11Texture2D* pBackBuffer = nullptr;
	auto result = mSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer);
	if (FAILED(result))
	{
		//Error( false, "Failed get back buffer!" );
		return false;
	}

	device->Release();
	context->Release();
	result = mRenderDevice->CreateRenderTargetView(pBackBuffer, 0, &mRenderTargetView);
	pBackBuffer->Release();

	UpdateViewport(mViewportWidth, mViewportHeight);

	D3D11_BLEND_DESC blenddesc = {};
	blenddesc.RenderTarget[0].BlendEnable = TRUE;
	blenddesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blenddesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blenddesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blenddesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blenddesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	blenddesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blenddesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	if (FAILED(mRenderDevice->CreateBlendState(&blenddesc, &mBlendState)))
		return false;

	mRenderDeviceContext->OMSetBlendState(mBlendState, NULL, 0xFFFFFFFF);

	return true;
}

// Initialize D3D11
bool DirectX11Render::InitializeDevices(ID3D11Device*& d, ID3D11DeviceContext*& dc)
{
	// Feature flags
	D3D_FEATURE_LEVEL featureLevels[] =
	{
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0,
		D3D_FEATURE_LEVEL_10_1,
		D3D_FEATURE_LEVEL_10_0,
	};

	int deviceFlags = 0;
#ifdef _DEBUG
	deviceFlags = D3D11_CREATE_DEVICE_DEBUG;
#endif

	D3D_FEATURE_LEVEL currentLevel;

	// Create device
	HRESULT result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, 0,
		deviceFlags, featureLevels, ARRAYSIZE(featureLevels),
		D3D11_SDK_VERSION, &d, &currentLevel, &dc);

	if (FAILED(result))
	{
		printf("Failed initialize DirectX 11 devices!\n");
		return false;
	}

	return true;
}

// Initialize Factory, device1 etc
bool DirectX11Render::FactorySetting(ID3D11Device* device, IDXGIFactory2*& factory2)
{
	IDXGIFactory1* pDxgiFactory1 = nullptr;
	IDXGIDevice1* pDxgiDevice = nullptr;
	auto result = device->QueryInterface(__uuidof(IDXGIDevice1), reinterpret_cast<void**>(&pDxgiDevice));
	if (FAILED(result))
		return false;

	IDXGIAdapter* pDxgiAdapter = nullptr;
	pDxgiDevice->GetAdapter(&pDxgiAdapter);

	// Get Factory
	result = pDxgiAdapter->GetParent(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&pDxgiFactory1));
	if (FAILED(result))
		return false;

	pDxgiDevice->SetMaximumFrameLatency(1);

#if _DEBUG
	DXGI_ADAPTER_DESC desc;
	pDxgiAdapter->GetDesc(&desc);
	printf("Adapter description: %ls\n", desc.Description);
#endif
	pDxgiAdapter->Release();
	pDxgiDevice->Release();

	// Get factory2
	result = pDxgiFactory1->QueryInterface(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&factory2));
	if (FAILED(result))
		return false;

	result = device->QueryInterface(__uuidof(ID3D11Device1), reinterpret_cast<void**>(&mRenderDevice));
	mRenderDevice->GetImmediateContext1(&mRenderDeviceContext);

	pDxgiFactory1->Release();

	return true;
}

// Initialize Swap chain
bool DirectX11Render::InitializeSwapChain()
{
	// Create SwapChain
	DXGI_SWAP_CHAIN_DESC1 scd = { };
	scd.Width = (UINT)mViewportWidth;
	scd.Height = (UINT)mViewportHeight;

	scd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	scd.Stereo = FALSE;
	scd.SampleDesc.Count = 1;
	scd.SampleDesc.Quality = 0;
	scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	scd.BufferCount = 2;

	scd.Scaling = DXGI_SCALING_NONE;

	// Microsoft DX11 team recommend use flip model,because
	// this model give less latency
	scd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;

	auto result = mDXGIFactoryL2->CreateSwapChainForHwnd(mRenderDevice,
		(HWND)mCurrentRenderWindow,
		&scd,
		nullptr,
		nullptr,
		&mSwapChain);

	if (FAILED(result))
	{
		printf("Failed create Swapchain!\n");
		return false;
	}

	return true;
}

// Update viewport
void DirectX11Render::UpdateViewport(float newWidth, float newHeight)
{
	D3D11_VIEWPORT vp = { };
	vp.Width = newWidth;
	vp.Height = newHeight;
	vp.MaxDepth = 1.0f;

	mRenderDeviceContext->RSSetViewports(1, &vp);
}

// Force draw data
void DirectX11Render::ForceDraw()
{
	if (mDrawManager->GetTotalVerticesCount() > 0)
	{
		if (GetAsyncKeyState(VK_TAB))
			mRenderDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
		else
			mRenderDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		UINT stride = sizeof(Vertex);
		UINT offset = 0;
		auto vertexBuffer = mDrawManager->GetVertexBuffer();
		mRenderDeviceContext->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);

		// Index
		auto indexBuffer = mDrawManager->GetIndexBuffer();
		mRenderDeviceContext->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);

		auto total = mDrawManager->GetTotalVerticesCount();
		auto firstVertexIndex = mDrawManager->GetFirstVertex();
		gTotalDrawCalls++;
		mRenderDeviceContext->DrawIndexed((total >> 2) * 6, 0, firstVertexIndex);

		mDrawManager->AccumulateCounters();
	}
}

// Prepare buffer based on image channels
unsigned char* DirectX11Render::PrepareImageBuffer(unsigned char* originalBuffer, int imageWidth, int imageHeight, int numberOfChannels)
{
	unsigned char* rgbaBuffer = nullptr;
	rgbaBuffer = new unsigned char[imageWidth * imageHeight * 4];
	if (numberOfChannels == 4)
	{
		// Convert RGBA to BGRA
		for (int i = 0; i < imageWidth * imageHeight; i++)
		{
			rgbaBuffer[i * 4] = originalBuffer[i * 4 + 2];			// B
			rgbaBuffer[i * 4 + 1] = originalBuffer[i * 4 + 1];		// G
			rgbaBuffer[i * 4 + 2] = originalBuffer[i * 4];			// R
			rgbaBuffer[i * 4 + 3] = originalBuffer[i * 4 + 3];      // A
		}
	}
	else if (numberOfChannels == 3)
	{
		// Convert RGBA to BGRA
		for (int i = 0; i < imageWidth * imageHeight; i++)
		{
			rgbaBuffer[i * 4] = originalBuffer[i * 3 + 2];			// B
			rgbaBuffer[i * 4 + 1] = originalBuffer[i * 3 + 1];		// G
			rgbaBuffer[i * 4 + 2] = originalBuffer[i * 3];			// R
			rgbaBuffer[i * 4 + 3] = 255;					        // A - if 3 channels A channel always is 255
		}
	}

	return rgbaBuffer;
}

// Add texture rect with custom UV
void DirectX11Render::AddTexturedRectUV(float x, float y, float width, float height, float u1, float v1, float u2, float v2, unsigned long color)
{
	/*if (mLastPassColored)
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();

		mLastPassColored = false;
	}

	if (mDrawManager->IsOverflow())
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
	}

	mRenderDeviceContext->PSSetShaderResources(0, 1, &mCurrentTexture);
	mShaderManager->InsertShaderData(true);

	mDrawManager->AddTextureVertex(x, y, u1, v1, color);
	mDrawManager->AddTextureVertex(x + width, y, u2, v1, color);
	mDrawManager->AddTextureVertex(x + width, y + height, u2, v2, color);
	mDrawManager->AddTextureVertex(x, y + height, u1, v2, color);*/
}

// Draw Text
void DirectX11Render::AddText(const char* text, float x, float y, unsigned long color, FontData*& font)
{
	if (!font->isLoaded)
		return;

	// Переключаем на текстурный режим
	if (mLastPassColored)
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
		mLastPassColored = false;
	}

	// Bind font texture
	mRenderDeviceContext->PSSetShaderResources(0, 1, &mCurrentTexture);
	mShaderManager->InsertShaderData(ShaderType::Font);

	auto len = strlen(text);
	float cursorX = x;
	float scale = 1.0f;

	// Calculate max height for this string
	float maxBearingY = 0;
	for (int i = 0; i < len; i++) {
		auto glyph = font->mGlyphs.find(int(text[i]));
		if (glyph != font->mGlyphs.end()) {
			maxBearingY = max(maxBearingY, glyph->second.bearingY);
		}
	}

	float topOffset = maxBearingY * scale;

	for (int i = 0; i < len; i++)
	{
		auto glyph = font->mGlyphs.find(int(text[i]))->second;

		float xpos = cursorX + glyph.bearingX * scale;
		if (text[i] == ' ')
		{
			cursorX += glyph.advanced * scale;
			continue;
		}

		float ypos = (y * scale) + topOffset - glyph.bearingY * scale;

		float w = glyph.width * scale;
		float h = glyph.height * scale;

		float u1 = glyph.u0;
		float v1 = glyph.v0;
		float u2 = glyph.u1;
		float v2 = glyph.v1;

		mDrawManager->AddTextureVertex(xpos, ypos, u1, v1, color);
		mDrawManager->AddTextureVertex(xpos + w, ypos, u2, v1, color);
		mDrawManager->AddTextureVertex(xpos + w, ypos + h, u2, v2, color);
		mDrawManager->AddTextureVertex(xpos, ypos + h, u1, v2, color);

		// For next char
		cursorX += glyph.advanced * scale;
	}
}

// Change image index
void DirectX11Render::SetImage(int index)
{
	if (index > mLoadedTextures.size() || index < 0)
	{
		mCurrentTexture = mLoadedTextures[0];
	}

	if (mOldCurrentTexture != mLoadedTextures[index])
	{
		mDrawManager->UnlockBuffer();
		ForceDraw();
		mDrawManager->ResetCounters();
		mDrawManager->LockBuffer();
		gTotalMaterialSwitches++;
	}

	mOldCurrentTexture = mCurrentTexture;
	mCurrentTexture = mLoadedTextures[index];
}

// Create image from memory
int DirectX11Render::CreateImageFromMemory(unsigned char* buffer, int width, int height, int channels)
{
	// Prepare buffer
	unsigned char* rgbaBuffer = PrepareImageBuffer(buffer, width, height, channels);

	// Texture 2D
	D3D11_TEXTURE2D_DESC texDesc = {};
	texDesc.Width = width;
	texDesc.Height = height;
	texDesc.MipLevels = 1;
	texDesc.ArraySize = 1;
	texDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	texDesc.SampleDesc.Count = 1;
	texDesc.Usage = D3D11_USAGE_DEFAULT;
	texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = rgbaBuffer;
	initData.SysMemPitch = width * 4;

	ID3D11Texture2D* mTexture = nullptr;
	HRESULT hr = mRenderDevice->CreateTexture2D(&texDesc, &initData, &mTexture);
	if (FAILED(hr)) {
		MessageBoxA(NULL, "Failed to create font texture", "Error", MB_OK);
		return -1;
	}

	// create SRV
	ID3D11ShaderResourceView* newSrv = nullptr;
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = texDesc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;

	hr = mRenderDevice->CreateShaderResourceView(mTexture, &srvDesc, &newSrv);

	// Free memory
	delete[] rgbaBuffer;
	rgbaBuffer = nullptr;

	int totalSRV = mLoadedTextures.size() == 0 ? 0 : mLoadedTextures.size();
	mLoadedTextures[totalSRV] = newSrv;

	return totalSRV;
}

// Export 
extern "C"
{
	__declspec(dllexport) IRender* CreateDirectX11Render()
	{
		return new DirectX11Render();
	}
}