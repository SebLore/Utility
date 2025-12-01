/*
* CommonTypes.h
* 
* A collection of types that are meant to be shared between C++ and HLSL to ensure parity between the CPU and GPU operations
* 
* TODO: make it work, currently doesn't wanna compile with a hlsl file
*/
#pragma once

#ifdef USING_COMMON_TYPES

#ifdef __cplusplus
	#include <DirectXMath.h>
	using float2 =		DirectX::XMFLOAT2;
	using float3 =		DirectX::XMFLOAT3;
	using float4 =		DirectX::XMFLOAT4;
	using float4x4 =	DirectX::XMFLOAT4X4;
	using matrix =		DirectX::XMMATRIX;
	using vector =		DirectX::XMVECTOR;
#endif

#ifdef __cplusplus
	#define CBUFFER(name) struct alignas(16) name
#else
	#define CBUFFER(name) cbuffer name
#endif // __cplusplus

// -- Data structures ---------------------------------------------------
static const unsigned int MAX_LIGHTS = 16;

struct TransformMatrices
{
	float4x4 world;
	float4x4 worldInv;
};

CBUFFER(Transform)
{
	TransformMatrices transform;
};

struct CameraData
{
	float4x4 view;
	float4x4 proj;
	float4x4 viewProj;
	float3 pos;
	float dt; // delta time for camera movement
};

CBUFFER(Camera)
{
	CameraData camera;
};

CBUFFER(Material)
{
	float3 ambientColor = { 0.1f, 0.1f, 0.1f };
	float shininess = 32.0f;
	float3 diffuseColor = { 1.0f, 1.0f, 1.0f };
	float alpha = 1.0f;
	float3 specularColor = { 1.0f, 1.0f, 1.0f };
	bool isTransparent = false;
};
#endif
