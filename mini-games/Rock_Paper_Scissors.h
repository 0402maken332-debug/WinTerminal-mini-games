#include <random>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
class Rock_Paper_Scossors {
private: 
    static inline HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE); // вывод
    static inline HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE); // ввод
    static inline HANDLE hGameOut = nullptr;
    static inline std::wstring rules = L"LEFT - rock  DOWN - scissors  RIGHT - paper";
    static inline std::wstring player = L"Player:      ";
    static inline std::wstring comp = L"Comps:       ";
    static inline int playerwins = 0;
    static inline int compwins = 0;
public:
    static void setupGameConsole(DWORD& oldInMode) {
        // 1. Создаём чистый экранный буфер, чтобы не портить историю консоли
        hGameOut = CreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            0, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr
        );
        SetConsoleActiveScreenBuffer(hGameOut);

        // 2. Скрываем мигающий курсор
        CONSOLE_CURSOR_INFO cursorInfo{ 1, FALSE };
        SetConsoleCursorInfo(hGameOut, &cursorInfo);

        // 3. Отключаем QuickEdit Mode (выделение мышью, которое замораживает консоль)
        GetConsoleMode(hIn, &oldInMode);
        DWORD newInMode = (oldInMode | ENABLE_EXTENDED_FLAGS) & ~ENABLE_QUICK_EDIT_MODE;
        SetConsoleMode(hIn, newInMode);

        // 4. Задаём заголовок окна
        SetConsoleTitleW(L"Rock Paper Scissors");
    }

    static void restoreConsole(DWORD oldInMode) {
        SetConsoleMode(hIn, oldInMode);
        SetConsoleActiveScreenBuffer(hOut);
        if (hGameOut) CloseHandle(hGameOut);
    }
    static void inline printrpcrules() {
        DWORD n;
        WriteConsoleOutputCharacterW(hGameOut, rules.c_str(), (DWORD)rules.size(), { 0,0 }, &n);
    }
static void inline printgame() {
    DWORD n;
    // 4 0
    // 4 15
    std::wstring pw = std::to_wstring(playerwins);
    std::wstring cw = std::to_wstring(compwins);
    WriteConsoleOutputCharacterW(hGameOut, player.c_str(), (DWORD)player.size(), { 0,5 }, &n);
    WriteConsoleOutputCharacterW(hGameOut, pw.c_str(), (DWORD)pw.size(), { 8, 5 }, &n);
    WriteConsoleOutputCharacterW(hGameOut, comp.c_str(), (DWORD)comp.size(), { 30,5 }, &n);
    WriteConsoleOutputCharacterW(hGameOut, cw.c_str(), (DWORD)cw.size(), { 37,5 }, &n);
}
static inline int checkwin(int playerchoice, int compchoice) {
    if (playerchoice == compchoice) return 3;
    if ((playerchoice == 1 && compchoice == 2) ||
        (playerchoice == 2 && compchoice == 3) ||
        (playerchoice == 3 && compchoice == 1)) {
        return 1;
    }
    return 2;
}
static inline void countwins(int playerchoice, int compchoice) {
    DWORD n;
    if (checkwin(playerchoice, compchoice) == 1) {
        playerwins++;
        WriteConsoleOutputCharacterW(hGameOut, L" Player wins ", 13, {12,4},&n);
    }
    else if (checkwin(playerchoice, compchoice) == 2) {
        WriteConsoleOutputCharacterW(hGameOut, L"Computer wins", 13, {12,4},&n);
        compwins++;
    }
    else {
        WriteConsoleOutputCharacterW(hGameOut, L"    Draws    ", 13, { 12,4 }, &n);
    }
}
static void inline game() {
    DWORD oldInmode;
    DWORD n;
    setupGameConsole(oldInmode);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 3);
    printrpcrules();
    FillConsoleOutputAttribute(hGameOut, BACKGROUND_BLUE | BACKGROUND_RED| BACKGROUND_GREEN, 43, { 0,0 }, & n);
    FillConsoleOutputAttribute(hGameOut, FOREGROUND_GREEN, 15, { 0,5 }, &n);
    FillConsoleOutputAttribute(hGameOut, FOREGROUND_RED, 15, { 30,5 }, &n);
    while (true) {
        printgame();
        INPUT_RECORD rec;
        ReadConsoleInputW(hIn, &rec, 1, &n);
        const KEY_EVENT_RECORD& k = rec.Event.KeyEvent;
        if (rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown) {
            int compchoice = dist(gen);
            switch (k.wVirtualKeyCode) {
            case VK_LEFT: {
                countwins(1, compchoice);
                break;
            }
            case VK_DOWN: {
                countwins(2, compchoice);
                break;
            }
            case VK_RIGHT: {
                countwins(3, compchoice);
                break;
            }
            case VK_UP: {
                restoreConsole(oldInmode);
                return;
            }
            }
        }
    }
}
};

