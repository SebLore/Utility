#pragma once

#include "DirectXMathWrapper.h"
#include "Constants.h"

#include "Camera/Camera.h"
#include "Geometry/Vertices.h"
#include "Lights/Lights.h"
#include "Geometry/Model.h"
#include "Abstraction/DXShader.h"

namespace AppData {
	static constexpr float eye_offset = 5.0f;
	static constexpr float camera_fov = 90.0f;
	static constexpr UINT g_nrOfCameras = 6;


	static constexpr CameraProperties GenerateAxisAlignedCamera(
		float3 eye)
	{
		return CameraProperties
		{
			eye,
			float3{0.0f, 0.0f, 0.0f},  // lookAt
			float3{0.0f, 1.0f, 0.0f},	 // up
			0.1f,	// nearZ
			20.0f,	// farZ
			camera_fov,	// fovY (degrees)
			cts::WINDOW_DEFAULT_WIDTH_F / cts::WINDOW_DEFAULT_HEIGHT_F, //aspect ratio
			1.0f,
			1.0f,	// width and height of the ortho projection
			false,		// false = perspective, true = orthographic
			false,		// false = lookAt,		true = lookTo
			VERTEX_SHADER // shader to bind buffer to
		};
	}
	constexpr CameraProperties gcx_CameraProperties[g_nrOfCameras] =
	{
		GenerateAxisAlignedCamera(float3{0.0f, 0.0f, -eye_offset}),	// z-
		GenerateAxisAlignedCamera(float3{0.0f, 0.0f, eye_offset}),	// z+
		GenerateAxisAlignedCamera(float3{0.0f, eye_offset, 0.0f}),	// y+
		GenerateAxisAlignedCamera(float3{0.0f, -eye_offset, 0.0f}),	// y-
		GenerateAxisAlignedCamera(float3{eye_offset, 0.0f, 0.0f}),	// x+
		GenerateAxisAlignedCamera(float3{-eye_offset, 0.0f, 0.0f})	// x-
	};

	constexpr UINT nrOfShaders = 3;
	struct ShaderProperties
	{
		std::wstring path;
		DX::SHADER_TYPE type;
		const D3D11_INPUT_ELEMENT_DESC* inputLayout = nullptr;
		UINT nrOfElements = 0;
	};
	const ShaderProperties g_shaderProperties[nrOfShaders] = {
		{L"VertexShader.hlsl", DX::VERTEX_SHADER, VertexPUN::inputLayout, VertexPUN::inputLayoutSize},
		{L"PixelShader.hlsl", DX::PIXEL_SHADER},
		{L"VSShadowMap.hlsl", DX::VERTEX_SHADER}
	};

	// ====================================
	// LightProperties
	// ====================================
	//	DX_LIGHT_TYPE type;
	//	float3 color = { 1.0f, 1.0f, 1.0f };
	//	float3 position = { 0.0f, 1.0f, 0.0f };
	//	float3 target = { 0.0f, 0.0f, 0.0f }; // target/direction
	//	float intensity = 1.0f;
	//	float min_range = 0.1f;  // min range for the light
	//	float max_range = 20.0f; // range, farZ for camera
	//	float angle = 60.0f; // degrees. angle or height/width of the ortho proj
	//	float width = 1.0f; // width of the ortho proj
	//	float height = 1.0f;
	//	bool lookTo = false;
	constexpr LightProperties gcx_LightProperties[] =
	{
		// {
		//	DX_LIGHT_TYPE::DIRECTIONAL_LIGHT,
		//	float3{ 0.5f, 0.5f, 0.5f },	 // white
		//	float3{ -5.0f, 0.5f, 5.0f }, // coming from the x-axis diagonally
		//	float3{ 0.0f, 0.0f, 0.0f },   // pointing at origin
		//	1.0f,
		//	0.1f,
		//	100.0f,
		//	0.0f,
		//	10.0f,
		//	10.0f,
		//	false
		//},
		//{
		//	DX_LIGHT_TYPE::DIRECTIONAL_LIGHT,
		//	float3{ 0.0f, 0.5f, 0.5f },	 // white
		//	float3{ 5.0f, 0.5f, 0.0f }, // coming from the x-axis diagonally
		//	float3{ 0.0f, 0.0f, 0.0f },   // pointing at origin
		//	1.0f,
		//	0.1f,
		//	10.0f,
		//	0.0f,
		//	50.0f,
		//	50,
		//	false
		//},
		{
			DX_LIGHT_TYPE::SPOT_LIGHT,
			float3{ 1.0f, 1.0f, 1.0f },
			float3{ 0.0f, 1.0f, -10.0f }, // center of the scene
			float3{ 0.0f, 0.0f, 1.0f },
			1.0f,
			0.1f,
			25.0f,
			60.0f,
			1.0f,
			1.0f,
			true
		},
		//{
		//	DX_LIGHT_TYPE::SPOT_LIGHT,
		//	float3{ 0.2f, 1.0f, 0.7f },
		//	float3{ 10.0f, 4.0f, 0.0f }, // center of the scene
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	50.0f,
		//	90.0f,
		//	1.0f,
		//	1.0f,
		//	false
		//},
		//{
		//	DX_LIGHT_TYPE::SPOT_LIGHT,
		//	float3{ 1.0f, 1.0f, 1.0f },
		//	float3{ -10.0f, 4.0f, 0.0f }, // coming from the corner
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	50.0f,
		//	90.0f,
		//	1.0f,
		//	1.0f,
		//	false
		////},
		//{
		//	DX_LIGHT_TYPE::POINT_LIGHT,
		//	float3{ 1.0f, 0.0f, 0.0f },
		//	float3{ 10.0f, 1.0f, 0.0f }, // above the centre
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	20.0f,
		//},
		//LightProperties{
		//	DX_LIGHT_TYPE::POINT_LIGHT,
		//	float3{ 1.0f, 0.0f, 0.0f },
		//	float3{ 10.0f, 1.0f, 0.0f }, // above the centre
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	20.0f,
		//},
		//LightProperties{
		//	DX_LIGHT_TYPE::POINT_LIGHT,
		//	float3{ 0.0f, 1.0f, 0.0f },
		//	float3{ -10.0f, 1.0f, 0.0f }, // coming from the corner
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	20.0f,
		//},
		//LightProperties{
		//	DX_LIGHT_TYPE::POINT_LIGHT,
		//	float3{ 0.0f, 0.0f, 1.0f },
		//	float3{ 0.0f, 1.0f, -10.0f }, // coming from the corner
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	20.0f,
		//},
		//LightProperties{
		//	DX_LIGHT_TYPE::POINT_LIGHT,
		//	float3{ 1.0f, 1.0f, 0.0f },
		//	float3{ 0.0f, 1.0f, 10.0f }, // coming from the corner
		//	float3{ 0.0f, 0.0f, 0.0f },
		//	1.0f,
		//	0.1f,
		//	20.0f,
		//}

	};
}
