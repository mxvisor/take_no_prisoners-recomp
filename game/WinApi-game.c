/*
 *  TNP Win32 import shim - link-correct stubs.
 *
 *  Every import resolves and every wrapper pops the correct number of
 *  stdcall arguments, so the port links. Each stub is weak: a strong
 *  definition in WinApi-game-impl.c overrides it. Added per function as
 *  runtime testing demands.
 *
 *  Generated: 2026-10-08
 */

#include "WinApi-game.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "WinApi.h"
#include "WinApi-kernel32.h"
#if defined(PTROFS_64BIT)
extern uint64_t pointer_offset;
#define GUEST_MEM(a) ((void *)(uintptr_t)((a) ? ((uint64_t)(a) + pointer_offset) : 0))
#else
#define GUEST_MEM(a) ((void *)(uintptr_t)(a))
#endif

#if defined(__GNUC__)
#define GAME_STUB __attribute__((weak))
#else
#define GAME_STUB
#endif

#ifndef TIMERR_NOERROR
#define TIMERR_NOERROR 0
#endif

#define eprintf(...) fprintf(stderr,__VA_ARGS__)

/* GAME_DEBUG_STUBS=1 reports the first calls of each function that is still a stub */
#include <stdio.h>
#include <stdlib.h>
#define GAME_STUBLOG(name) \
    do { \
        static int calls_; \
        if (calls_ < 3 && getenv("GAME_DEBUG_STUBS") != NULL) { calls_++; fprintf(stderr, "[stub %s]\n", name); } \
    } while (0)

#ifdef __cplusplus
extern "C" {
#endif

/* AllocConsole */
GAME_STUB uint32_t CCALL AllocConsole_c(void)
{
    GAME_STUBLOG("AllocConsole");
    return 0;
}

/* auxGetDevCapsA */
GAME_STUB uint32_t CCALL auxGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("auxGetDevCapsA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* auxGetNumDevs */
GAME_STUB uint32_t CCALL auxGetNumDevs_c(void)
{
    GAME_STUBLOG("auxGetNumDevs");
    return 0;
}

/* auxGetVolume */
GAME_STUB uint32_t CCALL auxGetVolume_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("auxGetVolume");
    (void)a0; (void)a1;
    return 0;
}

/* auxSetVolume */
GAME_STUB uint32_t CCALL auxSetVolume_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("auxSetVolume");
    (void)a0; (void)a1;
    return 0;
}

/* AVIFileExit */
GAME_STUB uint32_t CCALL AVIFileExit_c(void)
{
    GAME_STUBLOG("AVIFileExit");
    return 0;
}

/* AVIFileInit */
GAME_STUB uint32_t CCALL AVIFileInit_c(void)
{
    GAME_STUBLOG("AVIFileInit");
    return 0;
}

/* AVIStreamInfoA */
GAME_STUB uint32_t CCALL AVIStreamInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("AVIStreamInfoA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* AVIStreamLength */
GAME_STUB uint32_t CCALL AVIStreamLength_c(uint32_t a0)
{
    GAME_STUBLOG("AVIStreamLength");
    (void)a0;
    return 0;
}

/* AVIStreamOpenFromFileA */
GAME_STUB uint32_t CCALL AVIStreamOpenFromFileA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("AVIStreamOpenFromFileA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* AVIStreamRead */
GAME_STUB uint32_t CCALL AVIStreamRead_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    GAME_STUBLOG("AVIStreamRead");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

/* AVIStreamReadFormat */
GAME_STUB uint32_t CCALL AVIStreamReadFormat_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("AVIStreamReadFormat");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* AVIStreamRelease */
GAME_STUB uint32_t CCALL AVIStreamRelease_c(uint32_t a0)
{
    GAME_STUBLOG("AVIStreamRelease");
    (void)a0;
    return 0;
}

/* BeginPaint */
GAME_STUB uint32_t CCALL BeginPaint_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("BeginPaint");
    (void)a0; (void)a1;
    return 0;
}

/* ClientToScreen */
GAME_STUB uint32_t CCALL ClientToScreen_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("ClientToScreen");
    (void)a0; (void)a1;
    return 0;
}

/* CompareStringA */
GAME_STUB uint32_t CCALL CompareStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("CompareStringA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* CompareStringW */
GAME_STUB uint32_t CCALL CompareStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("CompareStringW");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* CreateEventA */
GAME_STUB uint32_t CCALL CreateEventA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("CreateEventA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* CreateProcessA */
GAME_STUB uint32_t CCALL CreateProcessA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9)
{
    GAME_STUBLOG("CreateProcessA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9;
    return 0;
}

/* DirectDrawEnumerateA */
GAME_STUB uint32_t CCALL DirectDrawEnumerateA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("DirectDrawEnumerateA");
    (void)a0; (void)a1;
    return 0;
}

/* DirectPlayCreate */
GAME_STUB uint32_t CCALL DirectPlayCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("DirectPlayCreate");
    (void)a0; (void)a1; (void)a2;
    return 0x80004001u; /* DPERR_UNSUPPORTED: no multiplayer yet, and no object is created */
}

/* DirectPlayEnumerateA */
GAME_STUB uint32_t CCALL DirectPlayEnumerateA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("DirectPlayEnumerateA");
    (void)a0; (void)a1;
    return 0x80004001u; /* DPERR_UNSUPPORTED: no multiplayer yet, and no object is created */
}

/* DirectPlayLobbyCreateA */
GAME_STUB uint32_t CCALL DirectPlayLobbyCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("DirectPlayLobbyCreateA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0x80004001u; /* DPERR_UNSUPPORTED: no multiplayer yet, and no object is created */
}

/* EndPaint */
GAME_STUB uint32_t CCALL EndPaint_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("EndPaint");
    (void)a0; (void)a1;
    return 0;
}

/* FillRect */
GAME_STUB uint32_t CCALL FillRect_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("FillRect");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* FindWindowA */
GAME_STUB uint32_t CCALL FindWindowA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("FindWindowA");
    (void)a0; (void)a1;
    return 0;
}

/* FlushFileBuffers */
GAME_STUB uint32_t CCALL FlushFileBuffers_c(uint32_t a0)
{
    GAME_STUBLOG("FlushFileBuffers");
    (void)a0;
    return 0;
}

/* FormatMessageA */
GAME_STUB uint32_t CCALL FormatMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    GAME_STUBLOG("FormatMessageA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

/* FreeConsole */
GAME_STUB uint32_t CCALL FreeConsole_c(void)
{
    GAME_STUBLOG("FreeConsole");
    return 0;
}

/* FreeEnvironmentStringsA */
GAME_STUB uint32_t CCALL FreeEnvironmentStringsA_c(uint32_t a0)
{
    GAME_STUBLOG("FreeEnvironmentStringsA");
    (void)a0;
    return 0;
}

/* FreeEnvironmentStringsW */
GAME_STUB uint32_t CCALL FreeEnvironmentStringsW_c(uint32_t a0)
{
    GAME_STUBLOG("FreeEnvironmentStringsW");
    (void)a0;
    return 0;
}

/* GetACP */
GAME_STUB uint32_t CCALL GetACP_c(void)
{
    GAME_STUBLOG("GetACP");
    return 0;
}

/* GetClientRect */
GAME_STUB uint32_t CCALL GetClientRect_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetClientRect");
    (void)a0; (void)a1;
    return 0;
}

/* GetCommandLineA */
GAME_STUB uint32_t CCALL GetCommandLineA_c(void)
{
    GAME_STUBLOG("GetCommandLineA");
    return 0;
}

/* GetCPInfo */
GAME_STUB uint32_t CCALL GetCPInfo_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetCPInfo");
    (void)a0; (void)a1;
return 0;
}

/* GetDriveTypeA */
uint32_t CCALL GetDriveTypeA_c(uint32_t a0)
{
    const char *p = (const char *)GUEST_MEM(a0);
    eprintf("GetDriveTypeA_c: %s\n", p ? p : "(null)");
    fprintf(stdout, ">>> GetDriveTypeA_c: '%s'\n", p ? p : "(null)");
    fflush(stdout);
    if (p == NULL) return 1;
    switch (toupper((unsigned char)p[0])) {
        case 'C': return 3; /* DRIVE_FIXED */
        case 'D': return 5; /* DRIVE_CDROM */
        default: return 1;  /* DRIVE_NO_ROOT_DIR */
    }
}

/* GetEnvironmentStrings */
GAME_STUB uint32_t CCALL GetEnvironmentStrings_c(void)
{
    GAME_STUBLOG("GetEnvironmentStrings");
    return 0;
}

/* GetEnvironmentStringsW */
GAME_STUB uint32_t CCALL GetEnvironmentStringsW_c(void)
{
    GAME_STUBLOG("GetEnvironmentStringsW");
    return 0;
}

/* GetExitCodeProcess */
GAME_STUB uint32_t CCALL GetExitCodeProcess_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetExitCodeProcess");
    (void)a0; (void)a1;
    return 0;
}

/* GetFileAttributesA */
GAME_STUB uint32_t CCALL GetFileAttributesA_c(uint32_t a0)
{
    GAME_STUBLOG("GetFileAttributesA");
    (void)a0;
    return 0;
}

/* GetFileInformationByHandle */
GAME_STUB uint32_t CCALL GetFileInformationByHandle_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetFileInformationByHandle");
    (void)a0; (void)a1;
    return 0;
}

/* GetFileType */
GAME_STUB uint32_t CCALL GetFileType_c(uint32_t a0)
{
    GAME_STUBLOG("GetFileType");
    (void)a0;
    return 0;
}

/* GetLocaleInfoA */
GAME_STUB uint32_t CCALL GetLocaleInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("GetLocaleInfoA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetLocaleInfoW */
GAME_STUB uint32_t CCALL GetLocaleInfoW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("GetLocaleInfoW");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetLocalTime */
GAME_STUB uint32_t CCALL GetLocalTime_c(uint32_t a0)
{
    GAME_STUBLOG("GetLocalTime");
    (void)a0;
    return 0;
}

/* GetLogicalDriveStringsA */
uint32_t CCALL GetLogicalDriveStringsA_c(uint32_t a0, uint32_t a1)
{
    static const char drives[] = "C:\\\0D:\\\0";
    eprintf("GetLogicalDriveStringsA_c: a0=%u, a1=%u\n", a0, a1);
    if (a1 == 0 || a0 < sizeof(drives)) return (uint32_t)sizeof(drives);
    memcpy(GUEST_MEM(a1), drives, sizeof(drives));
    ((char *)GUEST_MEM(a1))[sizeof(drives)] = 0;
    return (uint32_t)(sizeof(drives) - 1);
}

/* GetMenu */
GAME_STUB uint32_t CCALL GetMenu_c(uint32_t a0)
{
    GAME_STUBLOG("GetMenu");
    (void)a0;
    return 0;
}

/* GetModuleFileNameA */
GAME_STUB uint32_t CCALL GetModuleFileNameA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("GetModuleFileNameA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* GetModuleHandleA */
GAME_STUB uint32_t CCALL GetModuleHandleA_c(uint32_t a0)
{
    GAME_STUBLOG("GetModuleHandleA");
    (void)a0;
    return 0;
}

/* GetOEMCP */
GAME_STUB uint32_t CCALL GetOEMCP_c(void)
{
    GAME_STUBLOG("GetOEMCP");
    return 0;
}

/* GetProcAddress */
GAME_STUB uint32_t CCALL GetProcAddress_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetProcAddress");
    (void)a0; (void)a1;
    return 0;
}

/* GetStartupInfoA */
GAME_STUB uint32_t CCALL GetStartupInfoA_c(uint32_t a0)
{
    GAME_STUBLOG("GetStartupInfoA");
    (void)a0;
    return 0;
}

/* GetStdHandle */
GAME_STUB uint32_t CCALL GetStdHandle_c(uint32_t a0)
{
    GAME_STUBLOG("GetStdHandle");
    (void)a0;
    return 0;
}

/* GetStringTypeA */
GAME_STUB uint32_t CCALL GetStringTypeA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("GetStringTypeA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* GetStringTypeW */
GAME_STUB uint32_t CCALL GetStringTypeW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("GetStringTypeW");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetSystemPaletteEntries */
GAME_STUB uint32_t CCALL GetSystemPaletteEntries_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("GetSystemPaletteEntries");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetSystemTime */
GAME_STUB uint32_t CCALL GetSystemTime_c(uint32_t a0)
{
    GAME_STUBLOG("GetSystemTime");
    (void)a0;
    return 0;
}

/* GetTimeZoneInformation */
GAME_STUB uint32_t CCALL GetTimeZoneInformation_c(uint32_t a0)
{
    GAME_STUBLOG("GetTimeZoneInformation");
    (void)a0;
    return 0;
}

/* GetUserDefaultLCID */
GAME_STUB uint32_t CCALL GetUserDefaultLCID_c(void)
{
    GAME_STUBLOG("GetUserDefaultLCID");
    return 0;
}

/* GetVersion */
GAME_STUB uint32_t CCALL GetVersion_c(void)
{
    GAME_STUBLOG("GetVersion");
    return 0;
}

/* GetVolumeInformationA */
uint32_t CCALL GetVolumeInformationA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    const char *root = a0 ? (const char *)GUEST_MEM(a0) : "";
    fprintf(stdout, ">>> GetVolumeInformationA_c: root='%s'\n", root);
    fflush(stdout);
    eprintf("GetVolumeInformationA_c: root='%s'\n", root);
    if (toupper((unsigned char)root[0]) != 'D') { Winapi_SetLastError(3); return 0; }
    if (a1 && a2) { strncpy((char *)GUEST_MEM(a1), "TNP", a2); ((char *)GUEST_MEM(a1))[a2 - 1] = 0; }
    if (a3) *(uint32_t *)GUEST_MEM(a3) = 0x07B20100u;  /* Original CD serial number */
    if (a4) *(uint32_t *)GUEST_MEM(a4) = 255;
    if (a5) *(uint32_t *)GUEST_MEM(a5) = 0x1; /* FS_CASE_IS_PRESERVED */
    if (a6 && a7) { strncpy((char *)GUEST_MEM(a6), "CDFS", a7); ((char *)GUEST_MEM(a6))[a7 - 1] = 0; }
    return 1;
}

/* GetWindowLongA */
GAME_STUB uint32_t CCALL GetWindowLongA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetWindowLongA");
    (void)a0; (void)a1;
    return 0;
}

/* GetWindowRect */
GAME_STUB uint32_t CCALL GetWindowRect_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GetWindowRect");
    (void)a0; (void)a1;
    return 0;
}

/* GlobalAlloc */
GAME_STUB uint32_t CCALL GlobalAlloc_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("GlobalAlloc");
    (void)a0; (void)a1;
    return 0;
}

/* GlobalFree */
GAME_STUB uint32_t CCALL GlobalFree_c(uint32_t a0)
{
    GAME_STUBLOG("GlobalFree");
    (void)a0;
    return 0;
}

/* GlobalMemoryStatus */
GAME_STUB uint32_t CCALL GlobalMemoryStatus_c(uint32_t a0)
{
    GAME_STUBLOG("GlobalMemoryStatus");
    (void)a0;
    return 0;
}

/* GlobalSize */
GAME_STUB uint32_t CCALL GlobalSize_c(uint32_t a0)
{
    GAME_STUBLOG("GlobalSize");
    (void)a0;
    return 0;
}

/* HeapAlloc */
GAME_STUB uint32_t CCALL HeapAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("HeapAlloc");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* HeapCreate */
GAME_STUB uint32_t CCALL HeapCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("HeapCreate");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* HeapDestroy */
GAME_STUB uint32_t CCALL HeapDestroy_c(uint32_t a0)
{
    GAME_STUBLOG("HeapDestroy");
    (void)a0;
    return 0;
}

/* HeapFree */
GAME_STUB uint32_t CCALL HeapFree_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("HeapFree");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* HeapReAlloc */
GAME_STUB uint32_t CCALL HeapReAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("HeapReAlloc");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* HeapSize */
GAME_STUB uint32_t CCALL HeapSize_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("HeapSize");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ICClose */
GAME_STUB uint32_t CCALL ICClose_c(uint32_t a0)
{
    GAME_STUBLOG("ICClose");
    (void)a0;
    return 0;
}

/* ICDecompress */
GAME_STUB uint32_t CCALL ICDecompress_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("ICDecompress");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* ICLocate */
GAME_STUB uint32_t CCALL ICLocate_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("ICLocate");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* ICSendMessage */
GAME_STUB uint32_t CCALL ICSendMessage_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("ICSendMessage");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* IsBadCodePtr */
GAME_STUB uint32_t CCALL IsBadCodePtr_c(uint32_t a0)
{
    GAME_STUBLOG("IsBadCodePtr");
    (void)a0;
    return 0;
}

/* IsBadReadPtr */
GAME_STUB uint32_t CCALL IsBadReadPtr_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("IsBadReadPtr");
    (void)a0; (void)a1;
    return 0;
}

/* IsBadWritePtr */
GAME_STUB uint32_t CCALL IsBadWritePtr_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("IsBadWritePtr");
    (void)a0; (void)a1;
    return 0;
}

/* IsValidCodePage */
GAME_STUB uint32_t CCALL IsValidCodePage_c(uint32_t a0)
{
    GAME_STUBLOG("IsValidCodePage");
    (void)a0;
    return 0;
}

/* IsValidLocale */
GAME_STUB uint32_t CCALL IsValidLocale_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("IsValidLocale");
    (void)a0; (void)a1;
    return 0;
}

/* joyGetDevCapsA */
GAME_STUB uint32_t CCALL joyGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("joyGetDevCapsA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* joyGetNumDevs */
GAME_STUB uint32_t CCALL joyGetNumDevs_c(void)
{
    GAME_STUBLOG("joyGetNumDevs");
    return 0;
}

/* joyGetPosEx */
GAME_STUB uint32_t CCALL joyGetPosEx_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("joyGetPosEx");
    (void)a0; (void)a1;
    return 0;
}

/* KillTimer */
GAME_STUB uint32_t CCALL KillTimer_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("KillTimer");
    (void)a0; (void)a1;
    return 0;
}

/* LCMapStringA */
GAME_STUB uint32_t CCALL LCMapStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("LCMapStringA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* LCMapStringW */
GAME_STUB uint32_t CCALL LCMapStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("LCMapStringW");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* LoadLibraryA */
GAME_STUB uint32_t CCALL LoadLibraryA_c(uint32_t a0)
{
    GAME_STUBLOG("LoadLibraryA");
    (void)a0;
    return 0;
}

/* LocalFree */
GAME_STUB uint32_t CCALL LocalFree_c(uint32_t a0)
{
    GAME_STUBLOG("LocalFree");
    (void)a0;
    return 0;
}

/* lstrcpyA */
GAME_STUB uint32_t CCALL lstrcpyA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("lstrcpyA");
    (void)a0; (void)a1;
    return 0;
}

/* lstrlenA */
GAME_STUB uint32_t CCALL lstrlenA_c(uint32_t a0)
{
    GAME_STUBLOG("lstrlenA");
    (void)a0;
    return 0;
}

/* MapViewOfFile */
GAME_STUB uint32_t CCALL MapViewOfFile_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("MapViewOfFile");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* mciGetErrorStringA */
GAME_STUB uint32_t CCALL mciGetErrorStringA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("mciGetErrorStringA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* mciSendCommandA */
GAME_STUB uint32_t CCALL mciSendCommandA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("mciSendCommandA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* midiOutPrepareHeader */
GAME_STUB uint32_t CCALL midiOutPrepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("midiOutPrepareHeader");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiOutReset */
GAME_STUB uint32_t CCALL midiOutReset_c(uint32_t a0)
{
    GAME_STUBLOG("midiOutReset");
    (void)a0;
    return 0;
}

/* midiOutShortMsg */
GAME_STUB uint32_t CCALL midiOutShortMsg_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("midiOutShortMsg");
    (void)a0; (void)a1;
    return 0;
}

/* midiOutUnprepareHeader */
GAME_STUB uint32_t CCALL midiOutUnprepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("midiOutUnprepareHeader");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamClose */
GAME_STUB uint32_t CCALL midiStreamClose_c(uint32_t a0)
{
    GAME_STUBLOG("midiStreamClose");
    (void)a0;
    return 0;
}

/* midiStreamOpen */
GAME_STUB uint32_t CCALL midiStreamOpen_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("midiStreamOpen");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* midiStreamOut */
GAME_STUB uint32_t CCALL midiStreamOut_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("midiStreamOut");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamPause */
GAME_STUB uint32_t CCALL midiStreamPause_c(uint32_t a0)
{
    GAME_STUBLOG("midiStreamPause");
    (void)a0;
    return 0;
}

/* midiStreamPosition */
GAME_STUB uint32_t CCALL midiStreamPosition_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("midiStreamPosition");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamProperty */
GAME_STUB uint32_t CCALL midiStreamProperty_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("midiStreamProperty");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamRestart */
GAME_STUB uint32_t CCALL midiStreamRestart_c(uint32_t a0)
{
    GAME_STUBLOG("midiStreamRestart");
    (void)a0;
    return 0;
}

/* midiStreamStop */
GAME_STUB uint32_t CCALL midiStreamStop_c(uint32_t a0)
{
    GAME_STUBLOG("midiStreamStop");
    (void)a0;
    return 0;
}

/* MoveFileA */
GAME_STUB uint32_t CCALL MoveFileA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("MoveFileA");
    (void)a0; (void)a1;
    return 0;
}

/* MultiByteToWideChar */
GAME_STUB uint32_t CCALL MultiByteToWideChar_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("MultiByteToWideChar");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* OpenFileMappingA */
GAME_STUB uint32_t CCALL OpenFileMappingA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("OpenFileMappingA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* OutputDebugStringA */
GAME_STUB uint32_t CCALL OutputDebugStringA_c(uint32_t a0)
{
    GAME_STUBLOG("OutputDebugStringA");
    (void)a0;
    return 0;
}

/* PeekNamedPipe */
GAME_STUB uint32_t CCALL PeekNamedPipe_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("PeekNamedPipe");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* RaiseException */
GAME_STUB uint32_t CCALL RaiseException_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("RaiseException");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* RegCloseKey */
GAME_STUB uint32_t CCALL RegCloseKey_c(uint32_t a0)
{
    GAME_STUBLOG("RegCloseKey");
    (void)a0;
    return 0;
}

/* RegOpenKeyExA */
GAME_STUB uint32_t CCALL RegOpenKeyExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("RegOpenKeyExA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* RegQueryValueExA */
GAME_STUB uint32_t CCALL RegQueryValueExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("RegQueryValueExA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* ReleaseDC */
GAME_STUB uint32_t CCALL ReleaseDC_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("ReleaseDC");
    (void)a0; (void)a1;
    return 0;
}

/* ReplyMessage */
GAME_STUB uint32_t CCALL ReplyMessage_c(uint32_t a0)
{
    GAME_STUBLOG("ReplyMessage");
    (void)a0;
    return 0;
}

/* ResetEvent */
GAME_STUB uint32_t CCALL ResetEvent_c(uint32_t a0)
{
    GAME_STUBLOG("ResetEvent");
    (void)a0;
    return 0;
}

/* RtlUnwind */
GAME_STUB uint32_t CCALL RtlUnwind_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("RtlUnwind");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* SendMessageA */
GAME_STUB uint32_t CCALL SendMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("SendMessageA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* SetConsoleCtrlHandler */
GAME_STUB uint32_t CCALL SetConsoleCtrlHandler_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("SetConsoleCtrlHandler");
    (void)a0; (void)a1;
    return 0;
}

/* SetConsoleTitleA */
GAME_STUB uint32_t CCALL SetConsoleTitleA_c(uint32_t a0)
{
    GAME_STUBLOG("SetConsoleTitleA");
    (void)a0;
    return 0;
}

/* SetEndOfFile */
GAME_STUB uint32_t CCALL SetEndOfFile_c(uint32_t a0)
{
    GAME_STUBLOG("SetEndOfFile");
    (void)a0;
    return 0;
}

/* SetEnvironmentVariableA */
GAME_STUB uint32_t CCALL SetEnvironmentVariableA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("SetEnvironmentVariableA");
    (void)a0; (void)a1;
    return 0;
}

/* SetEvent */
GAME_STUB uint32_t CCALL SetEvent_c(uint32_t a0)
{
    GAME_STUBLOG("SetEvent");
    (void)a0;
    return 0;
}

/* SetForegroundWindow */
GAME_STUB uint32_t CCALL SetForegroundWindow_c(uint32_t a0)
{
    GAME_STUBLOG("SetForegroundWindow");
    (void)a0;
    return 0;
}

/* SetHandleCount */
GAME_STUB uint32_t CCALL SetHandleCount_c(uint32_t a0)
{
    GAME_STUBLOG("SetHandleCount");
    (void)a0;
    return 0;
}

/* SetRect */
GAME_STUB uint32_t CCALL SetRect_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("SetRect");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* SetStdHandle */
GAME_STUB uint32_t CCALL SetStdHandle_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("SetStdHandle");
    (void)a0; (void)a1;
    return 0;
}

/* SetTimer */
GAME_STUB uint32_t CCALL SetTimer_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("SetTimer");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* SetUnhandledExceptionFilter */
GAME_STUB uint32_t CCALL SetUnhandledExceptionFilter_c(uint32_t a0)
{
    GAME_STUBLOG("SetUnhandledExceptionFilter");
    (void)a0;
    return 0;
}

/* SetWindowLongA */
GAME_STUB uint32_t CCALL SetWindowLongA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("SetWindowLongA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* SetWindowPos */
GAME_STUB uint32_t CCALL SetWindowPos_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    GAME_STUBLOG("SetWindowPos");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

/* SetWindowTextA */
GAME_STUB uint32_t CCALL SetWindowTextA_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("SetWindowTextA");
    (void)a0; (void)a1;
    return 0;
}

/* SystemParametersInfoA */
GAME_STUB uint32_t CCALL SystemParametersInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("SystemParametersInfoA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* TerminateProcess */
GAME_STUB uint32_t CCALL TerminateProcess_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("TerminateProcess");
    (void)a0; (void)a1;
    return 0;
}

/* UnhandledExceptionFilter */
GAME_STUB uint32_t CCALL UnhandledExceptionFilter_c(uint32_t a0)
{
    GAME_STUBLOG("UnhandledExceptionFilter");
    (void)a0;
    return 0;
}

/* UnmapViewOfFile */
GAME_STUB uint32_t CCALL UnmapViewOfFile_c(uint32_t a0)
{
    GAME_STUBLOG("UnmapViewOfFile");
    (void)a0;
    return 0;
}

/* VirtualAlloc */
GAME_STUB uint32_t CCALL VirtualAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    GAME_STUBLOG("VirtualAlloc");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* VirtualFree */
GAME_STUB uint32_t CCALL VirtualFree_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("VirtualFree");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* WaitForInputIdle */
GAME_STUB uint32_t CCALL WaitForInputIdle_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("WaitForInputIdle");
    (void)a0; (void)a1;
    return 0;
}

/* WaitForSingleObject */
GAME_STUB uint32_t CCALL WaitForSingleObject_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("WaitForSingleObject");
    (void)a0; (void)a1;
    return 0;
}

/* WideCharToMultiByte */
GAME_STUB uint32_t CCALL WideCharToMultiByte_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    GAME_STUBLOG("WideCharToMultiByte");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
    return 0;
}

/* WinExec */
GAME_STUB uint32_t CCALL WinExec_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("WinExec");
    (void)a0; (void)a1;
    return 0;
}

/* WriteConsoleA */
GAME_STUB uint32_t CCALL WriteConsoleA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    GAME_STUBLOG("WriteConsoleA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* ws2_32.bind */
GAME_STUB uint32_t CCALL ws2_32_bind_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("ws2_32_bind");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ws2_32.closesocket */
GAME_STUB uint32_t CCALL ws2_32_closesocket_c(uint32_t a0)
{
    GAME_STUBLOG("ws2_32_closesocket");
    (void)a0;
    return 0;
}

/* ws2_32.gethostbyname */
GAME_STUB uint32_t CCALL ws2_32_gethostbyname_c(uint32_t a0)
{
    GAME_STUBLOG("ws2_32_gethostbyname");
    (void)a0;
    return 0;
}

/* ws2_32.gethostname */
GAME_STUB uint32_t CCALL ws2_32_gethostname_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("ws2_32_gethostname");
    (void)a0; (void)a1;
    return 0;
}

/* ws2_32.getsockname */
GAME_STUB uint32_t CCALL ws2_32_getsockname_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("ws2_32_getsockname");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ws2_32.htonl */
GAME_STUB uint32_t CCALL ws2_32_htonl_c(uint32_t a0)
{
    GAME_STUBLOG("ws2_32_htonl");
    (void)a0;
    return 0;
}

/* ws2_32.htons */
GAME_STUB uint32_t CCALL ws2_32_htons_c(uint32_t a0)
{
    GAME_STUBLOG("ws2_32_htons");
    (void)a0;
    return 0;
}

/* ws2_32.inet_addr */
GAME_STUB uint32_t CCALL ws2_32_inet_addr_c(uint32_t a0)
{
    GAME_STUBLOG("ws2_32_inet_addr");
    (void)a0;
    return 0;
}

/* ws2_32.inet_ntoa */
GAME_STUB uint32_t CCALL ws2_32_inet_ntoa_c(uint32_t a0)
{
    GAME_STUBLOG("ws2_32_inet_ntoa");
    (void)a0;
    return 0;
}

/* ws2_32.sendto */
GAME_STUB uint32_t CCALL ws2_32_sendto_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    GAME_STUBLOG("ws2_32_sendto");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* ws2_32.socket */
GAME_STUB uint32_t CCALL ws2_32_socket_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    GAME_STUBLOG("ws2_32_socket");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ws2_32.WSACleanup */
GAME_STUB uint32_t CCALL ws2_32_WSACleanup_c(void)
{
    GAME_STUBLOG("ws2_32_WSACleanup");
    return 0;
}

/* ws2_32.WSAStartup */
GAME_STUB uint32_t CCALL ws2_32_WSAStartup_c(uint32_t a0, uint32_t a1)
{
    GAME_STUBLOG("ws2_32_WSAStartup");
    (void)a0; (void)a1;
    return 0;
}

#ifdef __cplusplus
}
#endif