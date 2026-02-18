
#include <d3dcompiler.h>
#include "ShaderManager.h"
#include <cstdio>

const char pixshader[] = {
"sampler samp0; \n"
"Texture2D tex2D; \n"
"\n"
"struct PS_INPUT\n"
"{\n"
"	float4 pos : SV_POSITION; \n"
"	float2 tex : TEXCOORD; \n"
"	float4 col : COLOR; \n"
"}; \n"
"\n"
"float4 main( PS_INPUT input ) : SV_Target\n"
"{\n"
"	return tex2D.Sample( samp0, input.tex ) * input.col;\n"
"};\n"
};

const char pixshader_font[] = {
"sampler samp0; \n"
"Texture2D tex2D; \n"
"\n"
"struct PS_INPUT\n"
"{\n"
"	float4 pos : SV_POSITION; \n"
"	float2 tex : TEXCOORD; \n"
"	float4 col : COLOR; \n"
"}; \n"
"\n"
"float4 main( PS_INPUT input ) : SV_Target\n"
"{\n"
"   float alpha = tex2D.Sample(samp0,input.tex).a;"
"   alpha = smoothstep(0.5,0.7,alpha);"
"	return float4(input.col.rgb,alpha);\n"
"};\n"
};

const char pixshader_color[] = {
"struct PS_INPUT\n"
"{\n"
"	float4 pos : SV_POSITION; \n"
"	float2 tex : TEXCOORD; \n"
"	float4 col : COLOR; \n"
"}; \n"
"\n"
"float4 main( PS_INPUT input ) : SV_Target\n"
"{\n"
"    return input.col;\n"
"};\n"
};

const char vertshader[] = {
	"cbuffer ConstantData\n"
"{\n"
	"matrix orthoMatrix; \n"
"}; \n"
"\n"
"struct VS_INPUT\n"
"{\n"
"	float3 pos : POSITION; \n"
"	float2 tex : TEXCOORD; \n"
"	float4 col : COLOR; \n"
"}; \n"
"\n"
"struct PS_INPUT\n"
"{\n"
"	float4 pos : SV_POSITION; \n"
"	float2 tex : TEXCOORD; \n"
"	float4 col : COLOR; \n"
"}; \n"
"\n"
"PS_INPUT main( VS_INPUT input )\n"
"{\n"
"	PS_INPUT output; \n"
"	output.pos = mul( orthoMatrix, float4(input.pos,1.0) ); \n"
"	output.col = input.col; \n"
"	output.tex = input.tex; \n"
"		\n"
"	return output; \n"
"};"
};

matrix GetOrthoMatrix(float w, float h, float zn, float zf)
{
	matrix m = {
		2 / (w - 0),0,0,0,
		0,2 / (0 - h),0,0,
		0,0,1 / (zn - zf),0,
		(0 + w) / (0 - w),(0 + h) / (h - 0),zn / (zn - zf),1
	};

	return m;
}

template<typename Object>
void SafeRelease(Object obj)
{
	if (obj)
	{
		obj->Release();
		obj = nullptr;
	}
}

ShaderManager::ShaderManager(ID3D11Device1* device, ID3D11DeviceContext1* context)
{
	mRenderDevice = device;
	mRenderDeviceContext = context;

	mColoredPixelShader = nullptr;
	mTexturedPixelShader = nullptr;
	mFontPixelShader = nullptr;
	mSamplerState = nullptr;
	mVertexShader = nullptr;
	mInputLayout = nullptr;
	mVertexConstantBuffer = nullptr;

	mOldShaderType = ShaderType::Unknown;
}

ShaderManager::~ShaderManager()
{
	SafeRelease(mColoredPixelShader);
	SafeRelease(mTexturedPixelShader);
	SafeRelease(mFontPixelShader);
	SafeRelease(mSamplerState);
	SafeRelease(mVertexShader);
	SafeRelease(mInputLayout);
	SafeRelease(mVertexConstantBuffer);
}

// Initialize default shaders
bool ShaderManager::InitializeShaders()
{
	// Create base shaders
	ID3DBlob* shaderPS;
	ID3DBlob* shaderFontPS;
	ID3DBlob* shaderPS2;
	ID3DBlob* shaderVS;
	ID3DBlob* error;

	// Create shaders
	auto hr = D3DCompile(vertshader, strlen(vertshader), 0, 0, 0, "main", "vs_5_0", 0, 0, &shaderVS, &error);
	if (FAILED(hr))
	{
		printf("%s\n", (const char*)error->GetBufferPointer());
		return false;
	}

	// color shader
	hr = D3DCompile(pixshader_color, strlen(pixshader_color), 0, 0, 0, "main", "ps_5_0", 0, 0, &shaderPS2, &error);
	if (FAILED(hr))
		return false;

	hr = D3DCompile(pixshader, strlen(pixshader), 0, 0, 0, "main", "ps_5_0", 0, 0, &shaderPS, &error);
	if (FAILED(hr))
		return false;

	hr = D3DCompile(pixshader_font, strlen(pixshader_font), 0, 0, 0, "main", "ps_5_0", 0, 0, &shaderFontPS, &error);
	if (FAILED(hr))
		return false;

	// Create shaders
	if (FAILED(mRenderDevice->CreateVertexShader(shaderVS->GetBufferPointer(), shaderVS->GetBufferSize(), NULL, &mVertexShader))
		|| FAILED(mRenderDevice->CreatePixelShader(shaderPS->GetBufferPointer(), shaderPS->GetBufferSize(), NULL, &mTexturedPixelShader))
		|| FAILED(mRenderDevice->CreatePixelShader(shaderFontPS->GetBufferPointer(), shaderFontPS->GetBufferSize(), NULL, &mFontPixelShader))
		|| FAILED(mRenderDevice->CreatePixelShader(shaderPS2->GetBufferPointer(), shaderPS2->GetBufferSize(), NULL, &mColoredPixelShader)))
	{
		return false;
	}

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	UINT numElements = ARRAYSIZE(layout);

	if (FAILED(mRenderDevice->CreateInputLayout(layout, numElements, shaderVS->GetBufferPointer(), shaderVS->GetBufferSize(), &mInputLayout)))
	{
		return false;
	}

	// Create constant buffer for this shaders
	if (!CreateConstantBuffer())
		return false;

	// Create sampler state
	D3D11_SAMPLER_DESC desc = {};
	desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	desc.BorderColor[0] = desc.BorderColor[1] = desc.BorderColor[2] = desc.BorderColor[3] = 0;
	desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	desc.Filter = D3D11_FILTER_MIN_MAG_POINT_MIP_LINEAR;
	desc.MaxAnisotropy = 1;
	desc.MaxLOD = 0;
	desc.MinLOD = D3D11_FLOAT32_MAX;
	desc.MipLODBias = 0;

	mRenderDevice->CreateSamplerState(&desc, &mSamplerState);

	// Insert vertex shader
	mRenderDeviceContext->VSSetShader(mVertexShader, nullptr, 0);

	// Insert input layout
	mRenderDeviceContext->IASetInputLayout(mInputLayout);

	return true;
}

// Insert shader data
void ShaderManager::InsertShaderData(ShaderType shaderType)
{
	if (mOldShaderType == shaderType)
		return;
	else
		mOldShaderType = shaderType;

	// Insert pixel shader
	if (shaderType == ShaderType::Textured)
	{
		// Insert sampler
		mRenderDeviceContext->PSSetSamplers(0, 1, &mSamplerState);

		// Insert shader
		mRenderDeviceContext->PSSetShader(mTexturedPixelShader, nullptr, 0);
	}
	else if (shaderType == ShaderType::Font)
	{
		// Insert sampler
		mRenderDeviceContext->PSSetSamplers(0, 1, &mSamplerState);

		// Insert shader
		mRenderDeviceContext->PSSetShader(mFontPixelShader, nullptr, 0);
	}
	else
	{
		// Insert shader
		mRenderDeviceContext->PSSetShader(mColoredPixelShader, nullptr, 0);
	}
}

// Update constant buffer
void ShaderManager::UpdateConstantBuffer(float width, float height)
{
	if (mOldViewportWidth != width &&
		mOldViewportHeight != height)
	{
		mOldViewportWidth = width;
		mOldViewportHeight = height;

		ConstantBufferData c = { };
		c.matrix4x4 = GetOrthoMatrix(width, height, -0.1f, 1.0f);

		// Update 
		mRenderDeviceContext->UpdateSubresource((ID3D11Resource*)mVertexConstantBuffer,
			0, NULL, &c, 0, 0);

		// Insert vertex constant buffer
		mRenderDeviceContext->VSSetConstantBuffers(0, 1, &mVertexConstantBuffer);
	}
}

// Create constant buffer
bool ShaderManager::CreateConstantBuffer()
{
	// Create constant buffer
	D3D11_BUFFER_DESC cbDesc = { };
	cbDesc.ByteWidth = sizeof(ConstantBufferData);
	cbDesc.Usage = D3D11_USAGE_DEFAULT;
	cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	auto hr = mRenderDevice->CreateBuffer(&cbDesc, nullptr, &mVertexConstantBuffer);
	if (FAILED(hr))
		return false;

	return true;
}
