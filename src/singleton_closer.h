#pragma once
#include <Windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>

#define STATUS_INFO_LENGTH_MISMATCH 0xC0000004
#define SystemHandleInformation     16
#define ObjectNameInformation       1

typedef NTSTATUS(NTAPI* fnNtQuerySystemInformation)(ULONG, PVOID, ULONG, PULONG);
typedef NTSTATUS(NTAPI* fnNtQueryObject)(HANDLE, ULONG, PVOID, ULONG, PULONG);

#pragma pack(push, 1)
struct SYSTEM_HANDLE_TABLE_ENTRY_INFO {
    USHORT UniqueProcessId;
    USHORT CreatorBackTraceIndex;
    UCHAR  ObjectTypeIndex;
    UCHAR  HandleAttributes;
    USHORT HandleValue;
    PVOID  Object;
    ULONG  GrantedAccess;
};

struct SYSTEM_HANDLE_INFORMATION_T {
    ULONG NumberOfHandles;
    SYSTEM_HANDLE_TABLE_ENTRY_INFO Handles[1];
};

struct UNICODE_STRING_T {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR  Buffer;
};

struct OBJECT_NAME_INFORMATION {
    UNICODE_STRING_T Name;
};
#pragma pack(pop)

struct ClosedHandle {
    DWORD  pid;
    USHORT handleValue;
    std::wstring name;
};

int CloseRobloxSingletonEvents(
    const std::vector<DWORD>& robloxPids,
    std::function<void(const std::wstring&)> statusCallback = nullptr
);
