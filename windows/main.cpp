#include "Session.h"
#include <windows.h>
#include <shlobj.h>
#include <wrl.h>
#include <WebView2.h>


using Microsoft::WRL::ComPtr;
namespace fs = std::filesystem;

namespace
{
// MinGW не предоставляет WRL::Callback. WebView2 вызывает Invoke через COM.
// Три обработчика существуют до закрытия приложения и не владеют игровыми данными.
template <class Interface, class First, class Second>
class WebHandler final : public Interface
{
    IID id{};
    HRESULT (*function)(First, Second);

  public:
    WebHandler(const wchar_t *guid, HRESULT (*handler)(First, Second)) : function(handler)
    {
        IIDFromString(guid, &id);
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID requested, void **result) override
    {
        if (!result)
            return E_POINTER;
        *result = nullptr;
        if (requested != IID_IUnknown && requested != id)
            return E_NOINTERFACE;
        *result = static_cast<Interface *>(this);
        AddRef();
        return S_OK;
    }

    // Статические объекты не удаляются при освобождении последней ссылки.
    ULONG STDMETHODCALLTYPE AddRef() override { return 2; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE Invoke(First first, Second second) override
    {
        return function(first, second);
    }
};
bool hasFailed(HRESULT result)
{
    return result < 0;
}
const wchar_t title[] = L"Магазин необычных вещей — Тайна старого наследства";
const wchar_t page[] = L"https://quest.example/interface/index.html";
ComPtr<ICoreWebView2Controller> controller;
ComPtr<ICoreWebView2> view;
Session *session = nullptr;
fs::path gameFolder;
HWND window;
WINDOWPLACEMENT previous{sizeof(WINDOWPLACEMENT)};
bool fullscreen = false;

std::wstring wide(const std::string &text)
{
    int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0);
    std::wstring result(length, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), result.data(), length);
    return result;
}

HRESULT fail()
{
    MessageBoxW(window,
                L"Не удалось открыть окно игры. Проверьте установку Microsoft Edge WebView2 Runtime и "
                L"наличие папок assets и interface рядом с игрой.",
                title, MB_ICONERROR);
    PostMessageW(window, WM_CLOSE, 0, 0);
    return E_FAIL;
}

void resize()
{
    RECT rect{};
    GetClientRect(window, &rect);
    if (controller)
        controller->put_Bounds(rect);
}

void toggleScreen()
{
    if (!fullscreen)
    {
        GetWindowPlacement(window, &previous);
        MONITORINFO info{sizeof(MONITORINFO)};
        GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &info);
        const RECT &r = info.rcMonitor;
        SetWindowLongPtrW(window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(window, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top,
                     SWP_FRAMECHANGED);
    }
    else
    {
        SetWindowLongPtrW(window, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPlacement(window, &previous);
        SetWindowPos(window, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
    fullscreen = !fullscreen;
}

HRESULT onMessage(ICoreWebView2 *sender, ICoreWebView2WebMessageReceivedEventArgs *args)
{
    LPWSTR raw = nullptr;
    if (hasFailed(args->get_Source(&raw)))
        return E_FAIL;
    bool local = raw && wcscmp(raw, page) == 0;
    CoTaskMemFree(raw);
    if (!local || hasFailed(args->TryGetWebMessageAsString(&raw)))
        return E_INVALIDARG;
    std::wstring command(raw);
    CoTaskMemFree(raw);
    if (command == L"quit")
    {
        PostMessageW(window, WM_CLOSE, 0, 0);
        return S_OK;
    }
    if (command == L"fullscreen")
    {
        toggleScreen();
        return S_OK;
    }
    // Идентификаторы действий содержат только латинские буквы и цифры.
    std::string id;
    for (size_t i = 0; i < command.size(); ++i)
    {
        wchar_t symbol = command[i];
        if (symbol > 127)
            return E_INVALIDARG;
        id += static_cast<char>(symbol);
    }
    return sender->PostWebMessageAsJson(wide(session->handle(id)).c_str());
}

HRESULT onController(HRESULT hr, ICoreWebView2Controller *created)
{
    if (hasFailed(hr) || !created)
        return fail();
    controller = created;
    if (hasFailed(controller->get_CoreWebView2(view.GetAddressOf())))
        return fail();
    ComPtr<ICoreWebView2_3> local;
    IID localId{};
    if (hasFailed(IIDFromString(L"{A0D6DF20-3B92-416D-AA0C-437A9C727857}", &localId)) ||
        hasFailed(view->QueryInterface(localId, reinterpret_cast<void **>(local.GetAddressOf()))))
        return fail();
    // Виртуальный адрес разрешается в файлы приложения без сетевого сервера.
    if (hasFailed(local->SetVirtualHostNameToFolderMapping(L"quest.example", gameFolder.c_str(),
                                                           COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_DENY)))
        return fail();
    EventRegistrationToken token{};
    static WebHandler<ICoreWebView2WebMessageReceivedEventHandler, ICoreWebView2 *,
                      ICoreWebView2WebMessageReceivedEventArgs *>
        messages(L"{57213f19-00e6-49fa-8e07-898ea01ecbd2}", onMessage);
    if (hasFailed(view->add_WebMessageReceived(&messages, &token)))
        return fail();
    resize();
    controller->put_IsVisible(TRUE);
    if (hasFailed(view->Navigate(page)))
        return fail();
    return S_OK;
}

HRESULT onEnvironment(HRESULT hr, ICoreWebView2Environment *environment)
{
    if (hasFailed(hr) || !environment)
        return fail();
    static WebHandler<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler, HRESULT,
                      ICoreWebView2Controller *>
        callback(L"{6c4819f3-c9b7-4260-8127-c9f5bde7f68c}", onController);
    if (hasFailed(environment->CreateCoreWebView2Controller(window, &callback)))
        return fail();
    return S_OK;
}

LRESULT CALLBACK procedure(HWND hwnd, UINT message, WPARAM w, LPARAM l)
{
    switch (message)
    {
    case WM_SIZE:
        if (window)
            resize();
        return 0;
    case WM_GETMINMAXINFO:
        reinterpret_cast<MINMAXINFO *>(l)->ptMinTrackSize = {920, 590};
        return 0;
    case WM_DESTROY:
        if (controller)
            controller->Close();
        view.Reset();
        controller.Reset();
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, message, w, l);
    }
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    SetProcessDPIAware();
    if (hasFailed(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 1;
    WNDCLASSW cls{};
    cls.hInstance = instance;
    cls.lpszClassName = L"ArcaneShopWindow";
    cls.lpfnWndProc = procedure;
    cls.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    if (!RegisterClassW(&cls))
        return 1;
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int width = (work.right - work.left) * 94 / 100;
    int height = (work.bottom - work.top) * 92 / 100;
    if (width > height * 16 / 9)
        width = height * 16 / 9;
    window = CreateWindowExW(0, cls.lpszClassName, title, WS_OVERLAPPEDWINDOW,
                             (work.left + work.right - width) / 2, (work.top + work.bottom - height) / 2,
                             width, height, nullptr, nullptr, instance, nullptr);
    if (!window)
        return 1;
    ShowWindow(window, show);
    wchar_t exe[32768]{};
    GetModuleFileNameW(nullptr, exe, 32768);
    gameFolder = fs::path(exe).parent_path();
    PWSTR data = nullptr;
    if (hasFailed(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &data)))
        return fail();
    fs::path folder = fs::path(data) / L"ArcaneShop";
    CoTaskMemFree(data);
    Session currentSession(folder);
    session = &currentSession;
    static WebHandler<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler, HRESULT,
                      ICoreWebView2Environment *>
        callback(L"{4e8a3389-c9d8-4bd2-b6b5-124fee6cc14d}", onEnvironment);
    if (!fs::exists(gameFolder / L"interface/index.html") ||
        hasFailed(CreateCoreWebView2EnvironmentWithOptions(nullptr, (folder / L"WebView").c_str(),
                                                           nullptr, &callback)))
        fail();
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    CoUninitialize();
    return 0;
}
