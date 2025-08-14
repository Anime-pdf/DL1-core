#include <windows.h>

#include "logger/logger.h"

HINSTANCE gDllhInstance = nullptr;

DWORD WINAPI PayloadThread(LPVOID hModule) {
    MessageBoxA(nullptr, "Hello from proxy dll!", "Payload", MB_OK);
    g_Logger.Log("PayloadThread started successfully.");
    Sleep(5000);
    g_Logger.Log("PayloadThread finished waiting.");
    return 0;
}

BOOL ProcessAttach()
{
    g_Logger.Log("===== DLL ATTACHED! =====");
    if (HANDLE hThread = CreateThread(nullptr, 0, PayloadThread, gDllhInstance, 0, nullptr)) {
        g_Logger.Log("CreateThread successful.");
        CloseHandle(hThread);
    } else {
        g_Logger.Log("CreateThread FAILED.");
    }
    return TRUE;
}

BOOL ProcessDetach()
{
    g_Logger.Log("===== DLL DETACHED! =====");
    return TRUE;
}

BOOL WINAPI DllMain(HINSTANCE hInstDLL, DWORD dwReason, PVOID pvReserved)
{
    UNREFERENCED_PARAMETER(pvReserved);

    switch (dwReason)
    {
        case DLL_PROCESS_ATTACH:
            gDllhInstance = hInstDLL;
            return ProcessAttach();
        case DLL_PROCESS_DETACH:
            return ProcessDetach();
    }
    return TRUE;
}
