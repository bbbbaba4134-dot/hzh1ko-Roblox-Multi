# RobloxMulti - Build Instructions

## Requirements

- Windows 10/11 x64
- Visual Studio 2022 (with C++ desktop workload)
- CMake 3.20+

## Build with CMake (MSVC)

```
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

Output: `build\Release\RobloxMulti.exe`

## Build with Developer Command Prompt

```
cl /std:c++20 /O2 /W4 /utf-8 /DUNICODE /D_UNICODE /DWIN32_LEAN_AND_MEAN /DNOMINMAX ^
   /Fe:RobloxMulti.exe ^
   src\main.cpp src\singleton_closer.cpp src\process.cpp ^
   /link /SUBSYSTEM:WINDOWS /MANIFEST:EMBED /MANIFESTINPUT:app.manifest ^
   ntdll.lib comctl32.lib msimg32.lib shell32.lib gdi32.lib user32.lib kernel32.lib
```

## How It Works

1. Enumerates all system handles via `NtQuerySystemInformation(SystemHandleInformation)`
2. For handles owned by `RobloxPlayerBeta.exe`, queries names with `NtQueryObject`
3. Closes handles matching `roblox_singletonevent` via `DuplicateHandle(DUPLICATE_CLOSE_SOURCE)`
4. This removes Roblox's singleton lock, allowing a new instance to launch

## Notes

- Requires administrator privileges (handle enumeration needs SeDebugPrivilege)
- The manifest requests admin elevation automatically
- Does not modify any game files
