#pragma once
#include <Windows.h>
#include <TlHelp32.h>
#include <string>

class Memory
{
public:
    Memory();
    ~Memory();

    bool Attach(const wchar_t* processName);
    uintptr_t GetModuleBase(const wchar_t* moduleName);

    // Lecture mémoire
    template<typename T>
    T Read(uintptr_t address)
    {
        T value{};
        ReadProcessMemory(processHandle, (LPCVOID)address, &value, sizeof(T), nullptr);
        return value;
    }

    // Écriture mémoire
    template<typename T>
    bool Write(uintptr_t address, T value)
    {
        return WriteProcessMemory(processHandle, (LPVOID)address, &value, sizeof(T), nullptr);
    }

    HANDLE processHandle;
    DWORD processId;
};