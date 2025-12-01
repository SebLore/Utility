/*********************************************************************
 * @file   DXHelp.h
 * @brief Single include header to get up and running with D3D11 as fast as
 * possible. Don't use long term, just for quick tests and prototyping.
 *********************************************************************/
#pragma once

#include <d3d11.h>
#include <iostream>

#define WIN32_LEAN_AND_MEAN
#include <ShellScalingApi.h> // for SetProcessDPIAware
#include <windows.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

#include <Utility/Logging.h>

#define LOG_TAG "DXHelp"

#pragma comment(lib, "d3d11.lib")  // ensure the library is linked
#pragma comment(lib, "dxguid.lib") // for WKPID
#pragma comment(lib, "Shcore.lib") // for SetProcessDpiAwareness

namespace DXHelp
{

    LRESULT CALLBACK DefaultWndProc(HWND, UINT, WPARAM, LPARAM);

    inline HWND InitWindow(
        HINSTANCE      hInstance,
        int            width,
        int            height,
        const wchar_t* name,
        WNDPROC        wndProc = DefaultWndProc,
        LPVOID         lpParam = nullptr)
    {
        WNDCLASS wc      = {};
        wc.lpfnWndProc   = wndProc;
        wc.hInstance     = hInstance;
        wc.lpszClassName = L"OBJLoaderTestWin";
        RegisterClass(&wc);

        DWORD style = WS_OVERLAPPEDWINDOW;

        // https://learn.microsoft.com/en-us/windows/win32/api/shellscalingapi/nf-shellscalingapi-setprocessdpiawareness
        HRESULT hr = SetProcessDpiAwareness(PROCESS_SYSTEM_DPI_AWARE);
        if (FAILED(hr))
            LOG_WARN("Failed to set process DPI awareness.");

        UINT dpi = GetDpiForSystem();

        int  pixelWidth  = ::MulDiv(width, dpi, 96);
        int  pixelHeight = ::MulDiv(height, dpi, 96);
        RECT rc          = { 0, 0, pixelWidth, pixelHeight };
        // for high-DPI displays like my laptop
        // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-adjustwindowrectexfordpi
        AdjustWindowRectExForDpi(&rc, style, FALSE, 0, dpi);

        int winWidth  = rc.right - rc.left;
        int winHeight = rc.bottom - rc.top;

        HWND m_hwnd = CreateWindowEx(
            0,
            wc.lpszClassName,
            name,
            style,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            winWidth,
            winHeight,
            nullptr,
            nullptr,
            hInstance,
            lpParam);

        if (!m_hwnd)
        {
            std::cout << "CreateWindow failed." << "\n";
            return nullptr;
        }

        ::ShowWindow(m_hwnd, SW_SHOWDEFAULT);
        return m_hwnd;
    }

    inline bool InitD3D(
        HWND                     m_hwnd,
        IDXGISwapChain**         swapchain,
        ID3D11Device**           device,
        ID3D11DeviceContext**    m_context,
        ID3D11RenderTargetView** RTV,
        ID3D11DepthStencilView** DSV,
        ID3D11Texture2D**        depthStencil,
        ID3D11RasterizerState**  rasterizerState)
    {
        RECT rect = {};
        if (!GetClientRect(m_hwnd, &rect))
        {
            std::cout << "GetClientRect failed." << "\n";
            return false;
        }

        UINT m_width  = rect.right - rect.left;
        UINT m_height = rect.bottom - rect.top;

        DXGI_SWAP_CHAIN_DESC scd = {};
        scd.BufferCount          = 1;
        scd.BufferDesc.Width     = m_width;
        scd.BufferDesc.Height    = m_height;
        scd.BufferDesc.Format    = DXGI_FORMAT_R8G8B8A8_UNORM;
        scd.BufferUsage          = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        scd.OutputWindow         = m_hwnd;
        scd.SampleDesc.Count     = 1;
        scd.Windowed             = TRUE;
        UINT flags               = 0;
#ifdef _DEBUG
        flags = D3D11_CREATE_DEVICE_DEBUG;
#endif

        D3D_FEATURE_LEVEL fl;
        HRESULT           hr = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            flags,
            nullptr,
            0,
            D3D11_SDK_VERSION,
            &scd,
            swapchain,
            device,
            &fl,
            m_context);

        if (FAILED(hr))
        {
            std::cout << "D3D11CreateDeviceAndSwapChain failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }

        // RTV
        ComPtr<ID3D11Texture2D> backBuffer;
        hr = (*swapchain)->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
        if (FAILED(hr))
        {
            std::cout << "GetBuffer for back buffer failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }
        hr = (*device)->CreateRenderTargetView(backBuffer.Get(), nullptr, RTV);
        if (FAILED(hr))
        {
            std::cout << "CreateRenderTargetView failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }

        // DSV
        D3D11_TEXTURE2D_DESC dsd = {};
        dsd.Width                = m_width;
        dsd.Height               = m_height;
        dsd.MipLevels            = 1;
        dsd.ArraySize            = 1;
        dsd.Format               = DXGI_FORMAT_D24_UNORM_S8_UINT;
        dsd.SampleDesc.Count     = 1;
        dsd.Usage                = D3D11_USAGE_DEFAULT;
        dsd.BindFlags            = D3D11_BIND_DEPTH_STENCIL;
        hr = (*device)->CreateTexture2D(&dsd, nullptr, depthStencil);
        if (FAILED(hr))
        {
            std::cout << "CreateTexture2D for depth stencil failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }
        hr = (*device)->CreateDepthStencilView(*depthStencil, nullptr, DSV);
        if (FAILED(hr))
        {
            std::cout << "CreateDepthStencilView failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }
        (*m_context)->OMSetRenderTargets(1, RTV, *DSV);

        // Depth stencil state
        D3D11_DEPTH_STENCIL_DESC dsdsc = {};
        dsdsc.DepthEnable              = TRUE;
        dsdsc.DepthWriteMask           = D3D11_DEPTH_WRITE_MASK_ALL;
        dsdsc.DepthFunc                = D3D11_COMPARISON_LESS;
        dsdsc.StencilEnable            = FALSE;
        ComPtr<ID3D11DepthStencilState> depthStencilState;
        hr = (*device)->CreateDepthStencilState(&dsdsc, &depthStencilState);
        if (FAILED(hr))
        {
            std::cout << "CreateDepthStencilState failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }
        (*m_context)->OMSetDepthStencilState(depthStencilState.Get(), 1);

        // rasterizer state
        D3D11_RASTERIZER_DESC rsd = {};
        rsd.FillMode              = D3D11_FILL_SOLID;
        rsd.CullMode              = D3D11_CULL_BACK;
        rsd.DepthClipEnable       = TRUE;
        rsd.FrontCounterClockwise = FALSE; // Default is clockwise
        hr = (*device)->CreateRasterizerState(&rsd, rasterizerState);
        if (FAILED(hr))
        {
            std::cout << "CreateRasterizerState failed. HRESULT: 0x" << std::hex
                      << hr << "\n";
            return false;
        }
        (*m_context)->RSSetState(*rasterizerState);

        // Set viewport
        D3D11_VIEWPORT viewport = {};
        viewport.Width          = static_cast<float>(m_width);
        viewport.Height         = static_cast<float>(m_height);
        viewport.MinDepth       = 0.0f;
        viewport.MaxDepth       = 1.0f;
        (*m_context)->RSSetViewports(1, &viewport);

        return true;
    }

    inline bool CreateMeshFromData(
        ID3D11Device*         device,
        const float*          vertices,
        size_t                vertexCount,
        const unsigned*       indices,
        size_t                indexCount,
        ComPtr<ID3D11Buffer>& vertexBuffer,
        ComPtr<ID3D11Buffer>& indexBuffer)
    {
        if (!device)
        {
            std::cout << "Device is not initialized." << "\n";
            return false;
        }
        if (!vertices || vertexCount == 0 || !indices || indexCount == 0)
        {
            std::cout << "Invalid vertex or index data." << "\n";
            return false;
        }

        // Create vertex buffer
        D3D11_BUFFER_DESC vbd = {};
        vbd.Usage             = D3D11_USAGE_DEFAULT;
        vbd.ByteWidth         = static_cast<UINT>(sizeof(float) * vertexCount);
        vbd.BindFlags         = D3D11_BIND_VERTEX_BUFFER;

        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem                = vertices;

        HRESULT hr = device->CreateBuffer(&vbd, &initData, &vertexBuffer);
        if (FAILED(hr))
        {
            std::cout << "CreateBuffer for vertex buffer failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }

        // Create index buffer
        D3D11_BUFFER_DESC ibd = {};
        ibd.Usage             = D3D11_USAGE_DEFAULT;
        ibd.ByteWidth = static_cast<UINT>(sizeof(unsigned) * indexCount);
        ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;

        initData.pSysMem = indices;
        hr               = device->CreateBuffer(&ibd, &initData, &indexBuffer);
        if (FAILED(hr))
        {
            std::cout << "CreateBuffer for index buffer failed. HRESULT: 0x"
                      << std::hex << hr << "\n";
            return false;
        }
        return true;
    }

    inline void NameDeviceChildW(
        ID3D11DeviceChild* childPtr,
        UINT               dataSize,
        const wchar_t*     name)
    {
        childPtr->SetPrivateData(WKPDID_D3DDebugObjectNameW, dataSize, name);
    }

    inline void NameDeviceChild(
        ID3D11DeviceChild* childPtr,
        UINT               dataSize,
        const char*        name)
    {
        childPtr->SetPrivateData(WKPDID_D3DDebugObjectName, dataSize, name);
    }
} // namespace DXHelp

#undef LOG_TAG
