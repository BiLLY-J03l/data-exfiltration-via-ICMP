#pragma once
#include <windows.h>

int SendIcmpPayload(HANDLE hIcmp, const char* dstIP, const char* payload, DWORD timeout_ms);