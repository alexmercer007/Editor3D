// Editor3D.cpp : Define el punto de entrada de la aplicación.
//

#include "framework.h"
#include "Editor3D.h"



struct AppData {

    UI::MenuBar::menuBar* menuBar;
    ID2D1HwndRenderTarget* renderTarget;
    ID2D1SolidColorBrush* brush;
};

LRESULT CALLBACK WinPro( HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam ) {

   

    switch (uMsg) {

    case WM_SIZE:
    {
        AppData* appData = reinterpret_cast<AppData*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA)
            );

        if (appData && appData->renderTarget)
        {
            UINT width = LOWORD(lParam);
            UINT height = HIWORD(lParam);

            appData->renderTarget->Resize(
                D2D1_SIZE_U{ width, height }
            );
        }

        InvalidateRect(hwnd, nullptr, FALSE);

        return 0;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps{};
        BeginPaint(hwnd, &ps);

        AppData* appData = reinterpret_cast<AppData*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA)
            );

        if (appData != nullptr)
        {
            appData->brush->SetColor(D2D1_COLOR_F{ 26.0f / 255, 26.0f / 255, 24.0f / 255, 1.0f });

            HRESULT hr = appData->menuBar->drawMenuBar(
                appData->renderTarget,
                appData->brush
            );


        }

        EndPaint(hwnd, &ps);
        return 0;
    }
    


    case WM_DESTROY:
        
        PostQuitMessage(0);

        return 0;

    default:
        
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);

    }
  
     
};



int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow) {

    const wchar_t* winEditor = L"Editor3d";

    WNDCLASSEXW windXW = {};

    windXW.hInstance = hInstance;
    windXW.lpszClassName = winEditor;
    windXW.style = CS_HREDRAW | CS_VREDRAW;
    windXW.cbSize = sizeof(WNDCLASSEXW);
    windXW.hbrBackground = nullptr;
    windXW.lpfnWndProc = WinPro;

    if (!RegisterClassExW(&windXW)) {

        MessageBoxExW(

            nullptr,
            L"Error al iniciar WNDCLACSSEXW",
            L"error",
            MB_ICONERROR, 1);

        return 0;

    }




    HWND hwnd = CreateWindowExW(

        0,
        winEditor,
        winEditor,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1800,
        800,
        nullptr,
        nullptr,
        hInstance,
        nullptr);

    if (!hwnd) {

        MessageBoxExW(

            nullptr,
            L"Error al iniciar HWND",
            L"error",
            MB_ICONERROR, 1);

        return 0;

    }


    


    // Punteros d2d

    ID2D1Factory* d2dFactory = nullptr;
    ID2D1HwndRenderTarget* d2d1_pRenderTarget = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;



    // Punteros d3d11


    // ======================================================
    // DIRECT2D FACTORY
    // ------------------------------------------------------
    // Crea la fábrica principal de Direct2D.
    // Esta instancia será compartida por los componentes
    // de la interfaz (MenuBar, Panel, Button, etc.).
    //
    // Se crea una sola vez durante la inicialización
    // de la aplicación y se libera al finalizar.
    // ======================================================



    HRESULT D2D1CreateFactoryHr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_SINGLE_THREADED,
        __uuidof(ID2D1Factory),
        nullptr,
        reinterpret_cast<void**>(&d2dFactory)
    );


    if (FAILED(D2D1CreateFactoryHr)) {

        MessageBox(

            hwnd,
            L"Error al crear CreateHwndRenderTarget corrija el error de codigo",
            L"Error",
            MB_ICONERROR);

        return -1;

    };




    // Obtener dimensiones de la ventana

    RECT rect{};

    GetClientRect(hwnd, &rect);

    D2D1_SIZE_U size{
        static_cast<UINT32>(rect.right - rect.left),
        static_cast<UINT32>(rect.bottom - rect.top)
    };






    // Crear instancia de MenuBar

    UI::MenuBar::menuBar menuBar;
    


    HRESULT menuBarHr = menuBar.setCreateMenuBar(

        d2dFactory,
        &d2d1_pRenderTarget,
        hwnd,
        size,
        &brush);



    if (FAILED(menuBarHr)) {

        MessageBox(

            hwnd,
            L"Error en la inicialización de MenuBar corrija el error de codigo",
            L"Error",
            MB_ICONERROR);

        return -1;

    };

    AppData appData{
     &menuBar,
     d2d1_pRenderTarget,
     brush
    };

    SetWindowLongPtrW(
        hwnd,
        GWLP_USERDATA,
        reinterpret_cast<LONG_PTR>(&appData)
    );


    if (FAILED(menuBarHr)) {

        MessageBox(

            hwnd,
            L"Error en la inicialización de MenuBar corrija el error de codigo",
            L"Error",
            MB_ICONERROR);

        return -1;

    };






    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;

    // Bucle principal de mensajes:
    while (GetMessage(&msg, nullptr, 0, 0)) {

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }



    // Aquí inicializas tus ventanas y tu interfaz.

    // Al terminar la aplicación:


    if (d2dFactory) {

        d2dFactory->Release();
        d2dFactory = nullptr;

    }

    if (brush) {

        brush->Release();
        brush = nullptr;

    }


    if (d2d1_pRenderTarget) {

        d2d1_pRenderTarget->Release();
        d2d1_pRenderTarget = nullptr;

    }


   


    return (int) msg.wParam;
}




