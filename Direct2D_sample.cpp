#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <d2d1.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "d2d1.lib")

ID2D1Factory *pFactory = nullptr;
ID2D1HwndRenderTarget *pRenderTarget = nullptr;
ID2D1SolidColorBrush *pBrush = nullptr;

float x = 300.0f;
float y = 225.0f;
float speed = 3.0f;

template <typename T> void SafeRelease(T **ppT) {
    if (*ppT != nullptr) {
        (*ppT)->Release();
        *ppT = nullptr;
    }
}

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (uMsg) {
        case WM_SIZE: {
            if (pRenderTarget != nullptr) {
                D2D1_SIZE_U size = D2D1::SizeU(LOWORD(lParam), HIWORD(lParam));
                pRenderTarget->Resize(size);
            }
            return 0;
        }

        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }

        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}

int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    PWSTR,
    int nCmdShow
) {
    if (FAILED(D2D1CrrateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pFactory)) {
        return 0;
    }

    const wchar_t CLASS_NAME[] = L"Direct2D Sample Class";
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Direct2D Sample",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        600,
        450,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (hwnd == NULL) {
        SafeRelease(&pFactory);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (msg.message != WM_QUIT) {
        //
    }

    SafeRelease(&pFactory);

    return static_cast<int>(msg.wParam);
}
