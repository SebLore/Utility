#pragma once

#include "BaseUtils.h"

#include <d3d11.h>
#include <wrl/client.h>


#ifndef _WIN32
using UINT = unsigned int
#endif

namespace utils {
    namespace d3d11
    {
        using Microsoft::WRL::ComPtr;

        inline void CreateDeviceAndContext(
            ComPtr<ID3D11Device>& outDevice,
            ComPtr<ID3D11DeviceContext>& outContext,
            UINT creationFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT,
            D3D_FEATURE_LEVEL minFeatureLevel = D3D_FEATURE_LEVEL_11_0
        ) {
            D3D_FEATURE_LEVEL featureLevels[] =
            {
                D3D_FEATURE_LEVEL_12_1,
                D3D_FEATURE_LEVEL_12_0,
                D3D_FEATURE_LEVEL_11_1,
                D3D_FEATURE_LEVEL_11_0,
                D3D_FEATURE_LEVEL_10_1,
                D3D_FEATURE_LEVEL_10_0,
            };
            D3D_FEATURE_LEVEL selectedFeatureLevel;
            HRESULT hr = D3D11CreateDevice(
                nullptr,
                D3D_DRIVER_TYPE_HARDWARE,
                nullptr,
                creationFlags,
                featureLevels,
                sizeof(featureLevels) / sizeof(featureLevels[0]),
                D3D11_SDK_VERSION,
                &outDevice,
                &selectedFeatureLevel,
                &outContext
            );
            if (FAILED(hr)) {
                throw MyRuntimeErr("Failed to create D3D11 device and context.");
            }
            if (selectedFeatureLevel < minFeatureLevel) {
                throw MyRuntimeErr("Created device does not meet the minimum feature level requirement.");
            }
        }



    } // namespace d3d11
} // namespace utils
