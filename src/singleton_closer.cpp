#include "singleton_closer.h"
#include <algorithm>

static fnNtQuerySystemInformation pNtQuerySystemInformation = nullptr;
static fnNtQueryObject pNtQueryObject = nullptr;

static bool ResolveNtApis() {
    if (pNtQuerySystemInformation && pNtQueryObject)
        return true;

    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll)
        return false;

    pNtQuerySystemInformation = reinterpret_cast<fnNtQuerySystemInformation>(
        GetProcAddress(ntdll, "NtQuerySystemInformation"));
    pNtQueryObject = reinterpret_cast<fnNtQueryObject>(
        GetProcAddress(ntdll, "NtQueryObject"));

    return pNtQuerySystemInformation && pNtQueryObject;
}

static std::wstring QueryHandleName(HANDLE hDup) {
    ULONG retLen = 0;
    ULONG bufSize = 1024;
    std::vector<BYTE> buf(bufSize);

    NTSTATUS status = pNtQueryObject(
        hDup, ObjectNameInformation,
        buf.data(), bufSize, &retLen);

    if (status == STATUS_INFO_LENGTH_MISMATCH && retLen > 0) {
        buf.resize(retLen);
        status = pNtQueryObject(
            hDup, ObjectNameInformation,
            buf.data(), retLen, &retLen);
    }

    if (status < 0)
        return {};

    auto* nameInfo = reinterpret_cast<OBJECT_NAME_INFORMATION*>(buf.data());
    if (nameInfo->Name.Buffer && nameInfo->Name.Length > 0)
        return std::wstring(nameInfo->Name.Buffer, nameInfo->Name.Length / sizeof(WCHAR));

    return {};
}

int CloseRobloxSingletonEvents(
    const std::vector<DWORD>& robloxPids,
    std::function<void(const std::wstring&)> statusCallback)
{
    if (!ResolveNtApis())
        return -1;

    if (robloxPids.empty())
        return 0;

    ULONG bufSize = 1024 * 1024;
    std::vector<BYTE> handleInfoBuf;
    ULONG returnLength = 0;
    NTSTATUS status;

    do {
        handleInfoBuf.resize(bufSize);
        status = pNtQuerySystemInformation(
            SystemHandleInformation,
            handleInfoBuf.data(),
            bufSize,
            &returnLength);
        if (status == STATUS_INFO_LENGTH_MISMATCH)
            bufSize *= 2;
    } while (status == STATUS_INFO_LENGTH_MISMATCH && bufSize < 256 * 1024 * 1024);

    if (status < 0)
        return -1;

    auto* handleInfo = reinterpret_cast<SYSTEM_HANDLE_INFORMATION_T*>(handleInfoBuf.data());
    int closedCount = 0;

    for (ULONG i = 0; i < handleInfo->NumberOfHandles; i++) {
        auto& entry = handleInfo->Handles[i];
        DWORD pid = entry.UniqueProcessId;

        bool isRoblox = std::find(robloxPids.begin(), robloxPids.end(), pid) != robloxPids.end();
        if (!isRoblox)
            continue;

        HANDLE hProcess = OpenProcess(PROCESS_DUP_HANDLE, FALSE, pid);
        if (!hProcess)
            continue;

        HANDLE hDup = nullptr;
        BOOL dupOk = DuplicateHandle(
            hProcess,
            reinterpret_cast<HANDLE>(static_cast<uintptr_t>(entry.HandleValue)),
            GetCurrentProcess(),
            &hDup,
            0, FALSE, DUPLICATE_SAME_ACCESS);

        if (!dupOk || !hDup) {
            CloseHandle(hProcess);
            continue;
        }

        std::wstring name = QueryHandleName(hDup);
        CloseHandle(hDup);

        std::wstring nameLower = name;
        std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::towlower);

        if (nameLower.find(L"roblox_singletonevent") != std::wstring::npos) {
            HANDLE hDupClose = nullptr;
            DuplicateHandle(
                hProcess,
                reinterpret_cast<HANDLE>(static_cast<uintptr_t>(entry.HandleValue)),
                GetCurrentProcess(),
                &hDupClose,
                0, FALSE, DUPLICATE_CLOSE_SOURCE);

            if (hDupClose)
                CloseHandle(hDupClose);

            closedCount++;

            if (statusCallback)
                statusCallback(L"Closed singleton handle in PID " + std::to_wstring(pid));
        }

        CloseHandle(hProcess);
    }

    return closedCount;
}
