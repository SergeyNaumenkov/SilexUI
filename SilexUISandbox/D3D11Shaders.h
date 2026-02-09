/*

	Copyright 2026 Sergey Naumenkov

	File: D3D11Shaders.h
	Description: Default shaders for rendering also including shader manager
	Note: *null*

	Date: 08/02/2026

*/

#ifdef USE_D3D11_RENDERER
#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include <d3dcompiler.h>
#pragma comment(lib, "D3DCompiler.lib")

struct DefaultShaderConstantBuffer
{
	DirectX::XMMATRIX projectionMatrix;
};

class D3D11ShaderManager
{
public:
	D3D11ShaderManager(ID3D11Device*& device, ID3D11DeviceContext*& deviceContext);
	~D3D11ShaderManager();

	// Load default shaders
	bool LoadDefaultShaders(float screenWidth, float screenHeight);

	// Set shaders for frame
	void SetShaders();

	// Update projection matrix
	void UpdateProjectionMatrix();

protected:

	// Create constant buffer for default shaders
	bool CreateConstantBuffer();

private:
	ID3D11VertexShader* mCurrentVertexShader;
	ID3D11PixelShader* mCurrentPixelShader;
	ID3D11InputLayout* mCurrentInputLayout;

	// Devices
	ID3D11Device* mRenderDevice;
	ID3D11DeviceContext* mRenderDeviceContext;

	// Contant buffer
	ID3D11Buffer* mConstantBuffer;
	DefaultShaderConstantBuffer mProjectionMatrix;
};
#endif