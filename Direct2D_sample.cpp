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

HRESULT CreateGraphicsResources(HWND hwnd) {
    HRESULT hr = S_OK;
    if (pRenderTarget == nullptr) {
        RECT rc;
        GetClientRect(hwnd, &rc);
        D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);

        hr = pFactory->CreateHwndRenderTarget(
            D2D1::RenderTargetProperties(),
            D2D1::HwndRenderTargetProperties(hwnd, size),
            &pRenderTarget
        );

        if (SUCCEEDED(hr)) {
            hr = pRenderTarget->CreateSolidColorBrush(
                D2D1::ColorF(D2D1::ColorF::DeepSkyBlue),
                &pBrush
            );
        }
    }
    return hr;
}

void DiscardGraphicsResources() {
    SafeRelease(&pBrush);
    SafeRelease(&pRenderTarget);
}

void Paint(HWND hwnd) {
    if (FAILED(CreateGraphicsResources(hwnd))) {
        return;
    }

    pRenderTarget->BeginDraw();

    pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::Black));

    D2D1_ELLIPSE ellipse = D2D1::Ellipse(D2D1::Point2F(x, y), 20.0f, 20.0f);
    pRenderTarget->FillEllipse(ellipse, pBrush);

    HRESULT hr = pRenderTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        DiscardGraphicsResources();
    }
}

void Update() {
    if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000)) {
        x += speed;
    }
    if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000)) {
        x -= speed;
    }
    if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000)) {
        y += speed;
    }
    if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000)) {
        y -= speed;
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
            DiscardGraphicsResources();
            PostQuitMessage(0);
            return 0;
        }
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    PWSTR,
    int nCmdShow
) {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pFactory))) {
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
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } else {
            Update();
            Paint(hwnd);
        }
    }

    DiscardGraphicsResources();
    SafeRelease(&pFactory);

    return static_cast<int>(msg.wParam);
}
