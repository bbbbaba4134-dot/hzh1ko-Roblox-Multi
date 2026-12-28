#pragma once
#include <Windows.h>
#include <vector>
#include <string>
#include <cstdint>

std::vector<DWORD> FindProcessesByName(const std::wstring& name);
int CountRobloxInstances();
bool IsRobloxRunning();
