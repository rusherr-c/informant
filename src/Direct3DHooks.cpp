#include <Windows.h>

#include <d3d9.h>

#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"

#include "kiero.h"

#include "Valve.hpp"
#include "Shared.hpp"
#include "Source.hpp"

#include "Direct3DHooks.h"


extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
void PresentProxy();

// --------------------------------------------------------------------------- //
EndSceneFn oEndScene = nullptr;
ResetFn oReset = nullptr;

HWND gameHwnd = nullptr;
WNDPROC oWndProc = nullptr;
// --------------------------------------------------------------------------- //

bool initialized = false;

bool kiero_initialized = false;


// --------------------------------------------------------------------------- //
LRESULT CALLBACK hkWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (Source::m_pMenu->OnKeyEvent(hwnd, msg, wParam, lParam))
        return true; 

    return CallWindowProc(oWndProc, hwnd, msg, wParam, lParam);
}

// --------------------------------------------------------------------------- //
HRESULT __stdcall hkEndScene(LPDIRECT3DDEVICE9 device)
{
    if (!initialized)
    {
        D3DDEVICE_CREATION_PARAMETERS params;
        device->GetCreationParameters(&params);
        gameHwnd = params.hFocusWindow;

        oWndProc = (WNDPROC)SetWindowLongPtr(gameHwnd, GWLP_WNDPROC, (LONG_PTR)hkWndProc); // replace current wndproc with fake one

        
        // set that the hooked.cpp modules are initialized
        PresentProxy();

        initialized = true;
    }


    return oEndScene(device);
}

// --------------------------------------------------------------------------- //
HRESULT __stdcall hkReset(LPDIRECT3DDEVICE9 device, D3DPRESENT_PARAMETERS* params)
{
    __try
    {
        Source::m_pRenderer->OnLostDevice();
        Source::m_pMenu->OnLostDevice();

        auto hRet = oReset(device, params);

        Source::m_pRenderer->OnResetDevice();
        Source::m_pMenu->OnResetDevice();
        return hRet;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return oReset(device, params);
    }
}

// --------------------------------------------------------------------------- //
void Cleanup()
{
    if (gameHwnd && oWndProc)
        SetWindowLongPtr(gameHwnd, GWLP_WNDPROC, (LONG_PTR)oWndProc); // return to original wndproc

}

// --------------------------------------------------------------------------- //
namespace d3dhk {
    int hook() {
        auto result = kiero::init(kiero::RenderType::D3D9);
        if (result == kiero::Status::Success && !kiero_initialized) {
            if (!kiero::bind(42, (void**)&oEndScene, hkEndScene) == kiero::Status::Success)
                return HK_EndScene_failed;

            if (!kiero::bind(16, (void**)&oReset, hkReset) == kiero::Status::Success)
                return HK_Reset_failed;

            kiero_initialized = true;
            return HK_ALL_success;
        }
        else {
            assert(result != kiero::Status::AlreadyInitializedError);
            assert(result != kiero::Status::UnknownError);
            assert(result != kiero::Status::ModuleNotFoundError);
            assert(result != kiero::Status::NotInitializedError);
            assert(result != kiero::Status::NotSupportedError);

            kiero_initialized = false;
            return FNC_KIEROINIT_failed;
        }

        return HK_ALL_failed;
    }

    void unhook() {
        Cleanup();
        if (!kiero_initialized)
            kiero::shutdown();

        return;
    }

}