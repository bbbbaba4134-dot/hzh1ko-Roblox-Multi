#include "process.h"
#include <TlHelp32.h>
#include <algorithm>

std::vector<DWORD> FindProcessesByName(const std::wstring& name) {
    std::vector<DWORD> pids;

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return pids;

    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);

    if (Process32FirstW(snap, &pe)) {
        do {
            std::wstring exeName = pe.szExeFile;
            std::transform(exeName.begin(), exeName.end(), exeName.begin(), ::towlower);

            std::wstring target = name;
            std::transform(target.begin(), target.end(), target.begin(), ::towlower);

            if (exeName == target)
                pids.push_back(pe.th32ProcessID);
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return pids;
}

int CountRobloxInstances() {
    auto pids = FindProcessesByName(L"RobloxPlayerBeta.exe");
    return static_cast<int>(pids.size());
}

bool IsRobloxRunning() {
    return CountRobloxInstances() > 0;
}
