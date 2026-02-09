/*

	Copyright 2026 Sergey Naumenkov

	File: D3D11DefaultShaders.h
	Description: Byte code for default shaders for DirectX 11
	Note: *null*

	Date: 08/02/2026

*/

#ifdef USE_D3D11_RENDERER
#include <cstdint>

#pragma once

// Defaut vertex shader
const char* gD3D11DefaultVertexShader = R"(
        cbuffer ConstantBuffer : register(b0) {
            float4x4 projection;
        }
        
        struct VS_INPUT {
            float3 pos : POSITION;
			float2 uv: TEXCOORD;
            float4 col : COLOR;
        };
        
        struct PS_INPUT {
            float4 pos : SV_POSITION;
			float2 uv: TEXCOORD;
            float4 col : COLOR;
        };
        
        PS_INPUT main(VS_INPUT input) {
            PS_INPUT output;
            output.pos = mul(float4(input.pos, 1.0f), projection);
			output.uv = input.uv;
            output.col = input.col;
            return output;
        }
    )";
inline int gD3D11DefaultVertexShaderLength = (int)strlen(gD3D11DefaultVertexShader);

// Default pixel shader
const char* gD3D11DefaultPixelShader = R"(
        struct PS_INPUT {
            float4 pos : SV_POSITION;
			float2 uv: TEXCOORD;
            float4 col : COLOR;
        };
		//Texture2D Texture : register(t0);
		//SamplerState TextureSampler : register(s0);
        
        float4 main(PS_INPUT input) : SV_TARGET {
			//float a = Texture.Sample(TextureSampler, input.uv).a;
			//a = pow(a,0.6);
			return input.col;
        }
    )";
inline int gD3D11DefaultPixelShaderLength = (int)strlen(gD3D11DefaultPixelShader);

#endif