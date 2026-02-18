#pragma once

#include <d3d11_1.h>

struct matrix
{
	float m[4][4];
};

struct ConstantBufferData
{
	matrix matrix4x4;
};

enum class ShaderType
{
	Unknown, // default
	Colored,
	Textured,
	Font
};

class ShaderManager
{
public:
	ShaderManager(ID3D11Device1* device, ID3D11DeviceContext1* context);
	~ShaderManager();
	
	// Initialize default shaders
	bool InitializeShaders();

	// Insert shader data
	void InsertShaderData(ShaderType shaderType);

	// Update constant buffer
	void UpdateConstantBuffer(float width, float height);

protected:

	// Create constant buffer
	bool CreateConstantBuffer();

private:
	ID3D11Device1* mRenderDevice;
	ID3D11DeviceContext1* mRenderDeviceContext;

	ID3D11PixelShader* mColoredPixelShader;
	ID3D11PixelShader* mTexturedPixelShader;
	ID3D11PixelShader* mFontPixelShader;
	ID3D11SamplerState* mSamplerState;
	ID3D11VertexShader* mVertexShader;
	ID3D11InputLayout* mInputLayout;

	ID3D11Buffer* mVertexConstantBuffer;

	float mOldViewportWidth;
	float mOldViewportHeight;
	ShaderType mOldShaderType;
};