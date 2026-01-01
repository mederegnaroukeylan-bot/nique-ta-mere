#include <iostream>
#include <Windows.h>
#include <thread>
#include <vector>
#include <algorithm>
#include <cmath>
#include "memory.h"
#include "offsets.h"
#include "menu.h"

// ===== STRUCTURES =====
struct Vector3 {
    float x, y, z;
    float Distance(const Vector3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct ActiveOffsets {
    uintptr_t World;
    uintptr_t Armor;
    uintptr_t MaxHealth;
    uintptr_t Health;
    uintptr_t ReplayInterface;
} g_Offsets;

// ===== GLOBALS =====
Memory* g_pMemory = nullptr;
uintptr_t g_ModuleBase = 0;
int g_DetectedBuild = 0;
bool g_Running = true;
bool g_GodMode = false;
bool g_InfiniteArmor = false;

// ===== UTILS =====
bool IsValidPointer(uintptr_t ptr) {
    return (ptr > 0x10000 && ptr < 0x7FFFFFFFFFFF);
}

uintptr_t GetWorld(Memory& mem, uintptr_t moduleBase) {
    uintptr_t world = mem.Read<uintptr_t>(moduleBase + g_Offsets.World);
    return IsValidPointer(world) ? world : 0;
}

uintptr_t GetLocalPlayerPed(Memory& mem, uintptr_t moduleBase) {
    uintptr_t world = GetWorld(mem, moduleBase);
    if (!world) return 0;
    uintptr_t player = mem.Read<uintptr_t>(world + 0x08);
    return IsValidPointer(player) ? player : 0;
}

Vector3 GetPosition(Memory& mem, uintptr_t entity) {
    Vector3 pos = { 0, 0, 0 };
    if (!entity) return pos;
    pos.x = mem.Read<float>(entity + 0x90);
    pos.y = mem.Read<float>(entity + 0x94);
    pos.z = mem.Read<float>(entity + 0x98);
    return pos;
}

// ===== BUILD DETECTION =====
bool DetectBuild(Memory& mem, uintptr_t moduleBase)
{
    printf("[*] Auto-detecting FiveM build...\n");

    struct BuildTest {
        int buildNumber;
        uintptr_t worldOffset;
        const char* name;
    };

    BuildTest builds[] = {
        { 3258, Offsets::Build3258::World::Offset, "Build 3258" },
        { 3095, Offsets::Build3095::World::Offset, "Build 3095" },
        { 2944, Offsets::Build2944::World::Offset, "Build 2944" },
        { 2699, Offsets::Build2699::World::Offset, "Build 2699" }
    };

    for (int i = 0; i < 4; i++) {
        uintptr_t world = mem.Read<uintptr_t>(moduleBase + builds[i].worldOffset);

        if (IsValidPointer(world)) {
            printf("[+] Detected: %s\n", builds[i].name);
            g_DetectedBuild = builds[i].buildNumber;

            switch (g_DetectedBuild) {
            case 2699:
                g_Offsets.World = Offsets::Build2699::World::Offset;
                g_Offsets.Armor = Offsets::Build2699::Player::Armor;
                g_Offsets.MaxHealth = Offsets::Build2699::Player::MaxHealth;
                g_Offsets.Health = Offsets::Build2699::Player::Health;
                g_Offsets.ReplayInterface = Offsets::Build2699::ReplayInterface::Offset;
                break;
            case 2944:
                g_Offsets.World = Offsets::Build2944::World::Offset;
                g_Offsets.Armor = Offsets::Build2944::Player::Armor;
                g_Offsets.MaxHealth = Offsets::Build2944::Player::MaxHealth;
                g_Offsets.Health = Offsets::Build2944::Player::Health;
                g_Offsets.ReplayInterface = Offsets::Build2944::ReplayInterface::Offset;
                break;
            case 3095:
                g_Offsets.World = Offsets::Build3095::World::Offset;
                g_Offsets.Armor = Offsets::Build3095::Player::Armor;
                g_Offsets.MaxHealth = Offsets::Build3095::Player::MaxHealth;
                g_Offsets.Health = Offsets::Build3095::Player::Health;
                g_Offsets.ReplayInterface = Offsets::Build3095::ReplayInterface::Offset;
                break;
            case 3258:
                g_Offsets.World = Offsets::Build3258::World::Offset;
                g_Offsets.Armor = Offsets::Build3258::Player::Armor;
                g_Offsets.MaxHealth = Offsets::Build3258::Player::MaxHealth;
                g_Offsets.Health = Offsets::Build3258::Player::Health;
                g_Offsets.ReplayInterface = Offsets::Build3258::ReplayInterface::Offset;
                break;
            }
            return true;
        }
    }

    printf("[-] Could not detect build!\n");
    printf("[!] Your build (3570) is not supported yet.\n");
    printf("[!] The cheat will try to use Build 3258 offsets...\n");

    // Fallback sur Build 3258 pour Build 3570
    g_DetectedBuild = 3258;
    g_Offsets.World = Offsets::Build3258::World::Offset;
    g_Offsets.Armor = Offsets::Build3258::Player::Armor;
    g_Offsets.MaxHealth = Offsets::Build3258::Player::MaxHealth;
    g_Offsets.Health = Offsets::Build3258::Player::Health;
    g_Offsets.ReplayInterface = Offsets::Build3258::ReplayInterface::Offset;

    return true; // On continue quand même
}

// ===== GOD MODE THREAD =====
void GodModeThread()
{
    while (g_Running) {
        if (g_GodMode && g_pMemory && g_ModuleBase) {
            uintptr_t playerPed = GetLocalPlayerPed(*g_pMemory, g_ModuleBase);
            if (playerPed) {
                for (int i = 0; i < 5; i++) {
                    g_pMemory->Write<float>(playerPed + g_Offsets.Health, 200.0f);
                    g_pMemory->Write<float>(playerPed + g_Offsets.MaxHealth, 200.0f);
                }

                if (g_InfiniteArmor) {
                    g_pMemory->Write<float>(playerPed + g_Offsets.Armor, 100.0f);
                }
            }
        }
        Sleep(10);
    }
}

// ===== FEATURES =====
void SetArmor(Memory& mem, uintptr_t playerPed, float armor) {
    if (!playerPed) return;
    if (armor < 0.0f) armor = 0.0f;
    if (armor > 100.0f) armor = 100.0f;
    mem.Write<float>(playerPed + g_Offsets.Armor, armor);
}

// ===== MAIN =====
int main()
{
    SetConsoleTitleA("Pegasus - FiveM Cheat");

    printf("\n==========================================\n");
    printf("    PEGASUS - FiveM Cheat\n");
    printf("==========================================\n\n");
    printf("[+] Attaching to FiveM...\n\n");

    Memory mem;
    g_pMemory = &mem;

    const wchar_t* processNames[] = {
        L"FiveM_GTAProcess.exe",
        L"FiveM_b2699_GTAProcess.exe",
        L"FiveM_b2944_GTAProcess.exe",
        L"FiveM_b3095_GTAProcess.exe",
        L"FiveM_b3258_GTAProcess.exe",
        L"FiveM_b3570_GTAProcess.exe",
        L"GTA5.exe"
    };

    bool attached = false;
    for (int i = 0; i < 7; i++) {
        if (mem.Attach(processNames[i])) {
            wprintf(L"[+] Attached to: %s\n", processNames[i]);
            attached = true;
            break;
        }
    }

    if (!attached) {
        printf("[-] Process not found!\n");
        printf("[-] Make sure FiveM is running and you're in-game!\n");
        system("pause");
        return 0;
    }

    printf("[+] PID: %d\n\n", mem.processId);

    // Essayer tous les noms possibles de module
    uintptr_t moduleBase = 0;
    const wchar_t* moduleNames[] = {
        L"FiveM_GTAProcess.exe",
        L"FiveM_b3570_GTAProcess.exe",
        L"FiveM_b3258_GTAProcess.exe",
        L"FiveM_b3095_GTAProcess.exe",
        L"FiveM_b2944_GTAProcess.exe",
        L"FiveM_b2699_GTAProcess.exe",
        L"GTA5.exe"
    };

    for (int i = 0; i < 7; i++) {
        moduleBase = mem.GetModuleBase(moduleNames[i]);
        if (moduleBase) {
            wprintf(L"[+] Module found: %s\n", moduleNames[i]);
            break;
        }
    }

    if (!moduleBase) {
        printf("[-] Could not find module!\n");
        system("pause");
        return 0;
    }

    printf("[+] Module Base: 0x%llX\n", moduleBase);

    g_ModuleBase = moduleBase;

    if (!DetectBuild(mem, moduleBase)) {
        printf("[-] Failed to detect build!\n");
        system("pause");
        return 0;
    }

    printf("\n[+] Initializing menu...\n");

    g_Menu = new Menu();
    if (!g_Menu->Initialize()) {
        printf("[-] Failed to initialize menu!\n");
        system("pause");
        return 0;
    }

    printf("[+] Menu ready!\n");
    printf("[+] Starting God Mode thread...\n");

    std::thread godThread(GodModeThread);
    godThread.detach();

    printf("\n[+] All systems ready!\n");
    printf("[+] Press INSERT to open/close menu\n\n");

    // MAIN LOOP
    while (g_Menu->IsRunning()) {
        g_Menu->Render();
        Sleep(1);
    }

    // Cleanup
    g_Menu->Cleanup();
    delete g_Menu;
    g_Running = false;

    return 0;
}