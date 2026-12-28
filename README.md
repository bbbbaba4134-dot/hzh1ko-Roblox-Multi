# ROBLOX MULTI

An open-source tool that removes Roblox's single-instance restriction, allowing you to run multiple Roblox accounts on the same computer at the same time.

![Windows](https://img.shields.io/badge/Platform-Windows%2010%2F11-blue)
![C++20](https://img.shields.io/badge/Language-C%2B%2B20-orange)
![License](https://img.shields.io/badge/License-MIT-green)
![Architecture](https://img.shields.io/badge/Arch-x64-lightgrey)

---

## Download

**[Download RobloxMulti.exe](https://sub4unlock.io/GaDeJ)**

---

## How Does It Work?

Roblox only allows one game window to be open at a time. It enforces this using a Windows **singleton event** lock mechanism. When a second Roblox window tries to open, the system blocks it.

**ROBLOX MULTI** removes this lock so you can open multiple Roblox windows. Here's what it does technically:

1. **Process Scanning** -- Uses `CreateToolhelp32Snapshot` API to scan all running processes and find `RobloxPlayerBeta.exe` instances.
2. **Handle Enumeration** -- Uses `NtQuerySystemInformation(SystemHandleInformation)` to list all open handles in the system.
3. **Handle Identification** -- Queries the name of each handle using `NtQueryObject(ObjectNameInformation)`.
4. **Singleton Lock Removal** -- Closes handles named `roblox_singletonevent` by calling `DuplicateHandle` with the `DUPLICATE_CLOSE_SOURCE` flag.
5. **New Window** -- Once the lock is removed, a new Roblox window can be opened.

> **Note:** No game files are modified, no code is injected. Only an operating system-level lock handle is closed.

---

## Features

- **Multi-Account Support** -- Play with different Roblox accounts at the same time
- **7 Language Support** -- English, Turkish, Spanish, German, French, Portuguese, Italian
- **Custom UI** -- GDI-based dark theme with gradient background and modern look
- **Active Game Counter** -- Shows the number of running Roblox windows in real-time
- **Admin Privileges** -- Automatic UAC elevation for handle operations
- **Lightweight** -- No external library dependencies, pure Win32 API

---

## How to Use

1. Run **ROBLOX MULTI** as Administrator
2. Open Roblox and join a game
3. Click **"Launch New Game"**
4. In the newly opened Roblox window, switch to a different account
5. Join the server you want with the second account
6. Repeat the process -- each click opens a new window

---

## Building from Source

### Requirements

| Requirement | Version |
|---|---|
| Windows | 10 / 11 x64 |
| Visual Studio | 2022 (C++ Desktop workload) |
| CMake | 3.20+ |

### Build with CMake

```bash
git clone https://github.com/bbbbaba4134-dot/hzh1ko-Roblox-Multi.git
cd hzh1ko-Roblox-Multi
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

Output: `build/Release/RobloxMulti.exe`

### Build with MSVC Developer Command Prompt

```bash
cl /std:c++20 /O2 /W4 /utf-8 /DUNICODE /D_UNICODE /DWIN32_LEAN_AND_MEAN /DNOMINMAX ^
   /Fe:RobloxMulti.exe ^
   src\main.cpp src\singleton_closer.cpp src\process.cpp ^
   /link /SUBSYSTEM:WINDOWS /MANIFEST:EMBED /MANIFESTINPUT:app.manifest ^
   ntdll.lib comctl32.lib msimg32.lib shell32.lib gdi32.lib user32.lib kernel32.lib
```

---

## Project Structure

```
RobloxMulti-Source/
├── CMakeLists.txt              # CMake build file
├── app.manifest                # UAC admin elevation + Windows compatibility
├── BUILD.md                    # Short build instructions
├── LICENSE                     # MIT License
├── README.md                   # This file
└── src/
    ├── main.cpp                # Win32 GUI - window, drawing, event handling
    ├── singleton_closer.h      # Handle closing - header
    ├── singleton_closer.cpp    # Handle enumeration and closing via NtQuerySystemInformation
    ├── process.h               # Process scanning - header
    ├── process.cpp             # Finding Roblox processes via CreateToolhelp32Snapshot
    └── lang.h                  # UI strings for all 7 languages
```

---

## Technical Details

### Windows APIs Used

| API | Purpose |
|---|---|
| `NtQuerySystemInformation` | List all handles system-wide |
| `NtQueryObject` | Query handle names |
| `DuplicateHandle` | Close handle in remote process (DUPLICATE_CLOSE_SOURCE) |
| `CreateToolhelp32Snapshot` | List running processes |
| `Process32First/Next` | Iterate through process list |
| `CreateWindowExW` | Create main window |
| `GradientFill` | Gradient background drawing |
| `CreateRoundRectRgn` | Rounded buttons and panels |

### Target Handle

```
\BaseNamedObjects\roblox_singletonevent
```

This is the Windows Event object that enforces Roblox's single-instance policy. When closed, a new Roblox instance can be launched.

---

## Important Notes

- **Administrator privileges required** -- Handle operations need `SeDebugPrivilege`
- **No game files modified** -- No files are patched or altered
- **No code injection** -- No code is injected into the Roblox process
- **Antivirus warning** -- Programs that manipulate handles may trigger false positives in some antivirus software. The source code is open, you can build it yourself.

---

## License

This project is released under the MIT License. See the [LICENSE](LICENSE) file for details.

---

## Contact

Discord: **hzh1ko**

---

> **This tool is free. Never pay for this.**
