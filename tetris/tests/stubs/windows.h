#pragma once
// Stub for <windows.h> — allows Linux compilation of test targets.
// Only the symbols actually referenced by the production headers are defined.
#include <cstring>
typedef unsigned long DWORD;
typedef void* HANDLE;
#define STD_OUTPUT_HANDLE ((DWORD)-11)
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#define CP_UTF8 65001
inline HANDLE GetStdHandle(DWORD) { return nullptr; }
inline bool GetConsoleMode(HANDLE, DWORD*) { return false; }
inline bool SetConsoleMode(HANDLE, DWORD) { return false; }
inline int SetConsoleOutputCP(unsigned int) { return 0; }
inline DWORD GetTickCount() { return 0; }
inline void Sleep(DWORD) {}
