/*

	Copyright 2026 Sergey Naumenkov

	File: D3D11Shaders.cpp
	Description: Default shaders for rendering also including shader manager
	Note: *null*

	Date: 08/02/2026

*/

#ifdef USE_D3D11_RENDERER
#include "D3D11Shaders.h"

#include <iostream>

#include "D3D11DefaultShaders.h"

template<typename T>
inline void SafeRelease(T*& ptr) {
	if (ptr) {
		ptr->Release();
		ptr = nullptr;
	}
}

D3D11ShaderManager::D3D11ShaderManager(ID3D11Device*& device, ID3D11DeviceContext*& deviceContext)
{
	mCurrentVertexShader = nullptr;
	mCurrentPixelShader = nullptr;
	mCurrentInputLayout = nullptr;
	mConstantBuffer = nullptr;

	mRenderDevice = device;
	mRenderDeviceContext = deviceContext;
}

D3D11ShaderManager::~D3D11ShaderManager()
{
	SafeRelease(mCurrentVertexShader);
	SafeRelease(mCurrentPixelShader);
	SafeRelease(mCurrentInputLayout);
	SafeRelease(mConstantBuffer);
}

/// <summary>
/// Load default shaders
/// </summary>
/// <returns>true if all shaders created otherwise false</returns>
bool D3D11ShaderManager::LoadDefaultShaders(float screenWidth, float screenHeight)
{
	ID3DBlob* vsBlob = nullptr;
	ID3DBlob* psBlob = nullptr;
	ID3DBlob* errorBlob = nullptr;

	// Compile vertex shader
	auto hr = D3DCompile(gD3D11DefaultVertexShader, gD3D11DefaultVertexShaderLength, nullptr, nullptr, nullptr,
		"main", "vs_5_0", 0, 0, &vsBlob, &errorBlob);

	if (FAILED(hr))
	{
		printf("Failed compile Vertex shader! Error Message: \n%s", (const char*)errorBlob->GetBufferPointer());
		return false;
	}

	// Create pixel shader
	hr = D3DCompile(gD3D11DefaultPixelShader, gD3D11DefaultPixelShaderLength, nullptr, nullptr, nullptr,
		"main", "ps_5_0", 0, 0, &psBlob, &errorBlob);

	if (FAILED(hr))
	{
		printf("Failed compile Pixel shader! Error Message: \n%s", (const char*)errorBlob->GetBufferPointer());
		return false;
	}

	// Create shaders and other stuff

	// Vertex shader
	hr = mRenderDevice->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &mCurrentVertexShader);
	if (FAILED(hr))
	{
		printf("Failed create Vertex shader!\n");
		return false;
	}

	// Pixel shader
	hr = mRenderDevice->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &mCurrentPixelShader);
	if (FAILED(hr))
	{
		printf("Failed create Pixel shader!\n");
		return false;
	}

	// Create input layout
	D3D11_INPUT_ELEMENT_DESC layout[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, 20,D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};

	hr = mRenderDevice->CreateInputLayout(layout, 3, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &mCurrentInputLayout);
	if (FAILED(hr))
	{
		printf("Failed create Input layout!\n");
		return false;
	}

	// Release 
	SafeRelease(vsBlob);
	SafeRelease(psBlob);
	SafeRelease(errorBlob);

	// Create projection matrix
	mProjectionMatrix.projectionMatrix = DirectX::XMMatrixOrthographicOffCenterLH(
		0.0f, screenWidth,
		screenHeight, 0.0f,
		0.0f, 1.0f);
	mProjectionMatrix.projectionMatrix = DirectX::XMMatrixTranspose(mProjectionMatrix.projectionMatrix);

	// Create contant Buffer
	if (!CreateConstantBuffer())
		return false;

	return true;
}

/// <summary>
/// Set shaders for frame
/// </summary>
void D3D11ShaderManager::SetShaders()
{
	// Vertex shader
	mRenderDeviceContext->VSSetShader(mCurrentVertexShader, nullptr, 0);

	// Pixel shader
	mRenderDeviceContext->PSSetShader(mCurrentPixelShader, nullptr, 0);

	// Input layout
	mRenderDeviceContext->IASetInputLayout(mCurrentInputLayout);

	// Topology
	mRenderDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// Vertex contant buffer
	mRenderDeviceContext->VSSetConstantBuffers(0, 1, &mConstantBuffer);
}

/// <summary>
///	Update projection matrix
/// </summary>
void D3D11ShaderManager::UpdateProjectionMatrix()
{
	D3D11_MAPPED_SUBRESOURCE mapped;
	auto matrix = mProjectionMatrix.projectionMatrix;

	mRenderDeviceContext->Map(mConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	memcpy(mapped.pData, &matrix, sizeof(DefaultShaderConstantBuffer));
	mRenderDeviceContext->Unmap(mConstantBuffer, 0);
}

/// <summary>
/// Create constant buffer for default shaders
/// </summary>
/// <returns>true if constant buffer created otherwise false</returns>
bool D3D11ShaderManager::CreateConstantBuffer()
{
	D3D11_BUFFER_DESC constantBuffer = {};
	constantBuffer.ByteWidth = sizeof(DefaultShaderConstantBuffer);
	constantBuffer.Usage = D3D11_USAGE_DYNAMIC;
	constantBuffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	constantBuffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	auto res = mRenderDevice->CreateBuffer(&constantBuffer, nullptr, &mConstantBuffer);
	if (FAILED(res))
	{
		printf("Failed create Contant Buffer!\n");
		return false;
	}

	return true;
}

#endif