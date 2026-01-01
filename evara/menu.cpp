#include "menu.h"
#include "memory.h"
#include <dwmapi.h>
#include <stdio.h>

#pragma comment(lib, "dwmapi.lib")

Menu* g_Menu = nullptr;

// EXTERN GLOBALS
extern bool g_GodMode;
extern bool g_InfiniteArmor;
extern Memory* g_pMemory;
extern uintptr_t g_ModuleBase;
extern int g_DetectedBuild;

extern struct ActiveOffsets {
    uintptr_t World;
    uintptr_t Armor;
    uintptr_t MaxHealth;
    uintptr_t Health;
} g_Offsets;

// EXTERN FUNCTIONS
extern uintptr_t GetLocalPlayerPed(Memory& mem, uintptr_t moduleBase);
extern void SetArmor(Memory& mem, uintptr_t playerPed, float armor);

struct Vector3 {
    float x, y, z;
};
extern Vector3 GetPosition(Memory& mem, uintptr_t entity);

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static int g_ActiveTab = 0;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam))
        return true;

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool Menu::Initialize()
{
    m_ScreenWidth = GetSystemMetrics(SM_CXSCREEN);
    m_ScreenHeight = GetSystemMetrics(SM_CYSCREEN);

    m_Wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, L"PegasusOverlay", NULL };
    RegisterClassEx(&m_Wc);

    // Overlay transparent par-dessus le jeu
    m_Hwnd = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED,
        m_Wc.lpszClassName,
        L"Pegasus Overlay",
        WS_POPUP,
        0, 0, m_ScreenWidth, m_ScreenHeight,
        NULL, NULL, m_Wc.hInstance, NULL
    );

    // Rendre l'arrière-plan transparent
    SetLayeredWindowAttributes(m_Hwnd, RGB(0, 0, 0), 0, ULW_COLORKEY);
    SetLayeredWindowAttributes(m_Hwnd, 0, 255, LWA_ALPHA);

    MARGINS margins = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(m_Hwnd, &margins);

    ShowWindow(m_Hwnd, SW_SHOW);
    UpdateWindow(m_Hwnd);

    if (!CreateDeviceD3D())
        return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavNoCaptureKeyboard;
    io.IniFilename = nullptr;

    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowRounding = 8.0f;
    style.WindowBorderSize = 1.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.FrameBorderSize = 0.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.TabRounding = 4.0f;

    style.WindowPadding = ImVec2(15, 15);
    style.FramePadding = ImVec2(12, 8);
    style.ItemSpacing = ImVec2(12, 8);
    style.ItemInnerSpacing = ImVec2(8, 6);
    style.IndentSpacing = 20.0f;
    style.ScrollbarSize = 14.0f;

    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.08f, 0.10f, 0.98f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.12f, 0.12f, 0.14f, 1.00f);
    colors[ImGuiCol_Border] = ImVec4(0.25f, 0.25f, 0.28f, 0.50f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_Header] = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.22f, 0.25f, 1.00f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.30f, 0.30f, 0.33f, 1.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.15f, 0.17f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.22f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_Tab] = ImVec4(0.15f, 0.15f, 0.17f, 1.00f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_TabActive] = ImVec4(0.20f, 0.20f, 0.22f, 1.00f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.12f, 0.12f, 0.14f, 1.00f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.12f, 0.14f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.65f, 0.45f, 0.95f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.65f, 0.45f, 0.95f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.75f, 0.55f, 1.00f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.30f, 0.33f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.35f, 0.35f, 0.38f, 1.00f);
    colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.35f, 0.35f, 0.38f, 1.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.12f, 0.12f, 0.14f, 0.98f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.12f, 0.12f, 0.14f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.30f, 0.30f, 0.33f, 1.00f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.35f, 0.35f, 0.38f, 1.00f);

    ImGui_ImplWin32_Init(m_Hwnd);
    ImGui_ImplDX11_Init(m_Device, m_DeviceContext);

    return true;
}

bool Menu::CreateDeviceD3D()
{
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = m_Hwnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0,
        featureLevelArray, 2, D3D11_SDK_VERSION,
        &sd, &m_SwapChain, &m_Device, &featureLevel, &m_DeviceContext
    );

    if (hr != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

void Menu::CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    m_SwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer) {
        m_Device->CreateRenderTargetView(pBackBuffer, NULL, &m_RenderTargetView);
        pBackBuffer->Release();
    }
}

void Menu::Render()
{
    MSG msg;
    while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        if (msg.message == WM_QUIT)
            m_Running = false;
    }

    if (!m_Running)
        return;

    if (GetAsyncKeyState(VK_INSERT) & 1) {
        m_ShowMenu = !m_ShowMenu;
        if (m_ShowMenu) {
            // Menu visible - permettre les interactions
            SetWindowLong(m_Hwnd, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_LAYERED);
        }
        else {
            // Menu caché - transparent aux clics
            SetWindowLong(m_Hwnd, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED);
        }
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    if (m_ShowMenu)
    {
        ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(800, 600), ImGuiCond_FirstUseEver);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::Begin("##MainWindow", &m_ShowMenu, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);
        ImGui::PopStyleVar();

        // LEFT SIDEBAR
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.02f, 0.02f, 0.02f, 1.0f));
        ImGui::BeginChild("##LeftSidebar", ImVec2(130, 0), true, ImGuiWindowFlags_NoScrollbar);
        {
            ImGui::Dummy(ImVec2(0, 30));
            ImGui::Indent(40);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.65f, 0.45f, 0.95f, 1.0f));
            ImGui::Text("TZ");
            ImGui::PopStyleColor();
            ImGui::Unindent(40);

            ImGui::Dummy(ImVec2(0, 70));

            const char* tabNames[] = { "Player", "Weapons", "Visual", "Vehicle", "Misc", "Settings" };

            for (int i = 0; i < 6; i++) {
                ImGui::Indent(15);

                bool isActive = (g_ActiveTab == i);

                if (isActive) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.20f, 0.20f, 1.0f));
                    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
                }
                else {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.02f, 0.02f, 0.02f, 0.0f));
                }

                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.15f, 0.15f, 0.15f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.20f, 0.20f, 0.20f, 1.0f));

                char iconLabel[32];
                sprintf_s(iconLabel, "  %c  ##%d", 'A' + i, i);

                if (ImGui::Button(iconLabel, ImVec2(100, 60))) {
                    g_ActiveTab = i;
                }

                if (isActive) {
                    ImGui::PopStyleVar();
                }
                ImGui::PopStyleColor(3);
                ImGui::Unindent(15);

                ImGui::Spacing();
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleColor();

        ImGui::SameLine();

        // MAIN CONTENT
        ImGui::BeginChild("##MainContent", ImVec2(0, 0), false);
        {
            ImGui::Dummy(ImVec2(0, 30));
            ImGui::Indent(40);

            if (g_ActiveTab == 0) ImGui::Text("Player");
            else if (g_ActiveTab == 1) ImGui::Text("Weapons");
            else if (g_ActiveTab == 2) ImGui::Text("Visual");
            else if (g_ActiveTab == 3) ImGui::Text("Vehicle");
            else if (g_ActiveTab == 4) ImGui::Text("Misc");
            else if (g_ActiveTab == 5) ImGui::Text("Settings");

            ImGui::SameLine();
            float textWidth = ImGui::CalcTextSize("Build 0000").x;
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - textWidth - 40);
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Build %d", g_DetectedBuild);

            ImGui::Unindent(40);

            ImGui::Dummy(ImVec2(0, 50));
            ImGui::Indent(30);

            if (g_ActiveTab == 0) // PLAYER
            {
                ImGui::BeginChild("##LeftPanel", ImVec2(320, 0), true);
                {
                    ImGui::Dummy(ImVec2(0, 20));
                    ImGui::Indent(20);
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Features");
                    ImGui::Unindent(20);

                    ImGui::Dummy(ImVec2(0, 40));
                    ImGui::Indent(20);

                    ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(0.65f, 0.45f, 0.95f, 1.0f));
                    ImGui::Checkbox("God Mode", &g_GodMode);
                    ImGui::Spacing();
                    ImGui::Checkbox("Infinite Armor", &g_InfiniteArmor);
                    ImGui::PopStyleColor();

                    ImGui::Unindent(20);

                    ImGui::Dummy(ImVec2(0, 200));
                    ImGui::Indent(20);

                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.65f, 0.45f, 0.95f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.75f, 0.55f, 1.0f, 1.0f));

                    if (ImGui::Button("Set Armor (100)", ImVec2(280, 35))) {
                        if (g_pMemory && g_ModuleBase) {
                            uintptr_t playerPed = GetLocalPlayerPed(*g_pMemory, g_ModuleBase);
                            if (playerPed) {
                                SetArmor(*g_pMemory, playerPed, 100.0f);
                            }
                        }
                    }

                    ImGui::PopStyleColor(2);
                    ImGui::Unindent(20);
                }
                ImGui::EndChild();

                ImGui::SameLine();

                ImGui::BeginChild("##RightPanel", ImVec2(0, 0), true);
                {
                    ImGui::Dummy(ImVec2(0, 20));
                    ImGui::Indent(20);
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Player Info");
                    ImGui::Unindent(20);

                    ImGui::Dummy(ImVec2(0, 40));
                    ImGui::Indent(20);

                    if (g_pMemory && g_ModuleBase) {
                        uintptr_t playerPed = GetLocalPlayerPed(*g_pMemory, g_ModuleBase);
                        if (playerPed) {
                            float health = g_pMemory->Read<float>(playerPed + g_Offsets.Health);
                            float armor = g_pMemory->Read<float>(playerPed + g_Offsets.Armor);
                            Vector3 pos = GetPosition(*g_pMemory, playerPed);

                            ImGui::Text("Health: %.0f", health);
                            ImGui::Spacing();
                            ImGui::Text("Armor: %.0f", armor);
                            ImGui::Spacing();
                            ImGui::Spacing();
                            ImGui::Text("Position:");
                            ImGui::Text("X: %.2f", pos.x);
                            ImGui::Text("Y: %.2f", pos.y);
                            ImGui::Text("Z: %.2f", pos.z);
                        }
                    }

                    ImGui::Unindent(20);
                }
                ImGui::EndChild();
            }
            else if (g_ActiveTab == 2) // VISUAL
            {
                ImGui::BeginChild("##VisualContent", ImVec2(0, 0), true);
                {
                    ImGui::Dummy(ImVec2(0, 20));
                    ImGui::Indent(20);
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "ESP (Coming Soon)");
                    ImGui::Unindent(20);
                }
                ImGui::EndChild();
            }
            else if (g_ActiveTab == 5) // SETTINGS
            {
                ImGui::BeginChild("##SettingsContent", ImVec2(0, 0), true);
                {
                    ImGui::Dummy(ImVec2(0, 20));
                    ImGui::Indent(20);
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Controls");
                    ImGui::Unindent(20);

                    ImGui::Dummy(ImVec2(0, 40));
                    ImGui::Indent(20);
                    ImGui::Text("Press INSERT to hide/show menu");
                    ImGui::Unindent(20);

                    ImGui::Dummy(ImVec2(0, 60));
                    ImGui::Indent(20);

                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.0f));

                    if (ImGui::Button("Exit Cheat", ImVec2(150, 35))) {
                        m_Running = false;
                    }

                    ImGui::PopStyleColor(2);
                    ImGui::Unindent(20);
                }
                ImGui::EndChild();
            }

            ImGui::Unindent(30);
        }
        ImGui::EndChild();

        ImGui::End();
    }

    ImGui::Render();

    // Arrière-plan transparent (alpha à 0.0f)
    const float clear_color[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    m_DeviceContext->OMSetRenderTargets(1, &m_RenderTargetView, NULL);
    m_DeviceContext->ClearRenderTargetView(m_RenderTargetView, clear_color);

    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    m_SwapChain->Present(1, 0);
}

void Menu::CleanupRenderTarget()
{
    if (m_RenderTargetView) {
        m_RenderTargetView->Release();
        m_RenderTargetView = NULL;
    }
}

void Menu::CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (m_SwapChain) { m_SwapChain->Release(); m_SwapChain = NULL; }
    if (m_DeviceContext) { m_DeviceContext->Release(); m_DeviceContext = NULL; }
    if (m_Device) { m_Device->Release(); m_Device = NULL; }
}

void Menu::Cleanup()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();

    DestroyWindow(m_Hwnd);
    UnregisterClass(m_Wc.lpszClassName, m_Wc.hInstance);
}