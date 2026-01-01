#pragma once
#include <d3d11.h>
#include <Windows.h>
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

#pragma comment(lib, "d3d11.lib")

class Menu
{
public:
    bool Initialize();
    void Render();
    void Cleanup();
    bool IsRunning() { return m_Running; }

private:
    bool CreateDeviceD3D();
    void CleanupDeviceD3D();
    void CreateRenderTarget();
    void CleanupRenderTarget();

    HWND m_Hwnd = nullptr;
    WNDCLASSEX m_Wc = {};
    ID3D11Device* m_Device = nullptr;
    ID3D11DeviceContext* m_DeviceContext = nullptr;
    IDXGISwapChain* m_SwapChain = nullptr;
    ID3D11RenderTargetView* m_RenderTargetView = nullptr;
    bool m_Running = true;
    bool m_ShowMenu = true;

    // AJOUTÉ POUR L'OVERLAY
    int m_ScreenWidth = 0;
    int m_ScreenHeight = 0;
};

extern Menu* g_Menu;