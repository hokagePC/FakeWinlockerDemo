
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>
#include <vector>
#include <sstream>

static ULONGLONG started = 0;
static ULONGLONG warningUntil = 0;

const char* reaper = R"ART(
                ...
              ;::::;
            ;::::; :;
          ;:::::'   :;
         ;:::::;     ;.
        ,:::::'       ;           OOO\
        ::::::;       ;          OOOOO\
        ;:::::;       ;         OOOOOOOO
       ,;::::::;     ;'         / OOOOOOO
     ;:::::::::`. ,,,;.        /  / DOOOOOO
   .';:::::::::::::::::;,     /  /     DOOOO
  ,::::::;::::::;;;;::::;,   /  /        DOOO
 ;`::::::`'::::::;;;::::: ,#/  /          DOOO
 :`:::::::`;::::::;;::: ;::#  /            DOOO
 ::`:::::::`;:::::::: ;::::# /              DOO
 `:`:::::::`;:::::: ;::::::#/               DOO
  :::`:::::::`;; ;:::::::::##                OO
  ::::`:::::::`;::::::::;:::#                OO
  `:::::`::::::::::::;'`:;::#                O
   `:::::`::::::::;' /  / `:#
    ::::::`:::::;'  /  /   `#
)ART";

void centered(HDC dc, const wchar_t* text, int y, int size, COLORREF color)
{
    RECT r;
    GetClientRect(WindowFromDC(dc), &r);
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);

    HFONT font = CreateFontW(
        size, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas"
    );

    HFONT old = (HFONT)SelectObject(dc, font);
    DrawTextW(dc, text, -1, &r, DT_CENTER | DT_TOP | DT_NOPREFIX);
    SelectObject(dc, old);
    DeleteObject(font);
}

void watermark(HDC dc)
{
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(210, 210, 210));
    HFONT f = CreateFontW(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
    HFONT old = (HFONT)SelectObject(dc, f);
    TextOutW(dc, 16, 14, L"DEMO MODE — ЭТО ИМИТАЦИЯ", 25);
    SelectObject(dc, old);
    DeleteObject(f);
}

void paint(HWND hwnd, HDC dc)
{
    RECT r;
    GetClientRect(hwnd, &r);

    ULONGLONG now = GetTickCount64();
    ULONGLONG elapsed = now - started;
    int scene = elapsed < 8000 ? 0 : (elapsed < 16000 ? 1 : 2);

    COLORREF bg = scene == 0 ? RGB(5, 5, 5) :
                  scene == 1 ? RGB(120, 0, 0) :
                               RGB(5, 8, 22);

    HBRUSH brush = CreateSolidBrush(bg);
    FillRect(dc, &r, brush);
    DeleteObject(brush);

    if (warningUntil > now)
    {
        centered(dc, L"ЗАМЕЧЕНА И ОСТАНОВЛЕНА", 190, 28, RGB(255, 70, 70));
        centered(dc, L"ПОПЫТКА ОБМАНУТЬ СИСТЕМУ", 235, 28, RGB(255, 70, 70));
        centered(dc, L"Это только визуальная имитация.", 310, 20, RGB(255, 255, 255));
        centered(dc, L"ESC — выход", 350, 20, RGB(255, 255, 255));
        watermark(dc);
        return;
    }

    if (scene == 0)
    {
        centered(dc, L"ВАС ЗАМЕТИЛИ", 65, 32, RGB(255, 50, 50));
        centered(dc, L"   .------.   ", 190, 28, RGB(230, 230, 230));
        centered(dc, L"  /  o  o  \\  ", 225, 28, RGB(230, 230, 230));
        centered(dc, L" |    __    | ", 260, 28, RGB(230, 230, 230));
        centered(dc, L"  \\ '----' /  ", 295, 28, RGB(230, 230, 230));
        centered(dc, L"   '------'   ", 330, 28, RGB(230, 230, 230));

        SetTextColor(dc, RGB(230, 40, 40));
        SetBkMode(dc, TRANSPARENT);
        HFONT f = CreateFontW(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
        HFONT old = (HFONT)SelectObject(dc, f);
        for (int i = 0; i < 6; ++i)
        {
            std::wstring line = L"BOOT ERROR : " + std::to_wstring(1000 + i * 317);
            TextOutW(dc, 25, 90 + i * 28, line.c_str(), (int)line.size());
        }
        SelectObject(dc, old);
        DeleteObject(f);
    }
    else if (scene == 1)
    {
        std::istringstream input(reaper);
        std::string line;
        std::vector<std::string> lines;
        while (std::getline(input, line))
            lines.push_back(line);

        int visible = (int)((elapsed - 8000) / 350) + 1;
        if (visible > (int)lines.size()) visible = (int)lines.size();

        SetTextColor(dc, RGB(255, 255, 255));
        SetBkMode(dc, TRANSPARENT);
        HFONT f = CreateFontA(17, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");
        HFONT old = (HFONT)SelectObject(dc, f);

        int y = 65;
        for (int i = 0; i < visible; ++i)
        {
            TextOutA(dc, 35, y, lines[i].c_str(), (int)lines[i].size());
            y += 23;
        }

        SelectObject(dc, old);
        DeleteObject(f);
    }
    else
    {
        centered(dc, L"УПС! ВЫ ПОДВЕРГЛИСЬ", 90, 27, RGB(255, 80, 80));
        centered(dc, L"МАСШТАБНОЙ ХАКЕРСКОЙ АТАКЕ...", 130, 23, RGB(255, 80, 80));
        centered(dc, L"48:00:00", 205, 42, RGB(255, 255, 255));
        centered(dc, L"Связь: @Popkas", 285, 21, RGB(180, 190, 220));
        centered(dc, L"[ ДЕМО-ПОЛЕ ВВОДА ]", 350, 20, RGB(180, 190, 220));
        centered(dc, L"Ничего не заблокировано. Файлы не затронуты.", 420, 17, RGB(130, 220, 160));
        centered(dc, L"Это вымышленная сцена для демонстрации.", 450, 17, RGB(130, 220, 160));
    }

    watermark(dc);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
        started = GetTickCount64();
        SetTimer(hwnd, 1, 100, nullptr);
        return 0;

    case WM_TIMER:
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;

    case WM_KEYDOWN:
        if (wp == VK_ESCAPE)
        {
            DestroyWindow(hwnd);
            return 0;
        }
        if (wp == VK_F1)
        {
            warningUntil = GetTickCount64() + 3000;
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        paint(hwnd, dc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    const wchar_t CLASS_NAME[] = L"FakeWinlockerDemoWindow";

    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"FakeWinlockerDemo — Visual Simulation",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1000, 650,
        nullptr, nullptr, instance, nullptr
    );

    if (!hwnd) return 1;

    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
