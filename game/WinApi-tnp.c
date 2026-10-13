/*
 *  TNP Win32 import shim - link-correct stubs.
 *
 *  Every import resolves and every wrapper pops the correct number of
 *  stdcall arguments, so the port links. Each stub is weak: a strong
 *  definition in WinApi-tnp-impl.c overrides it. Added per function as
 *  runtime testing demands.
 *
 *  Generated: 2026-10-08
 */

#include "WinApi-tnp.h"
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
#define TNP_STUB __attribute__((weak))
#else
#define TNP_STUB
#endif

#ifndef TIMERR_NOERROR
#define TIMERR_NOERROR 0
#endif

#define eprintf(...) fprintf(stderr,__VA_ARGS__)

/* TNP_DEBUG_STUBS=1 reports the first calls of each function that is still a stub */
#include <stdio.h>
#include <stdlib.h>
#define TNP_STUBLOG(name) \
    do { \
        static int calls_; \
        if (calls_ < 3 && getenv("TNP_DEBUG_STUBS") != NULL) { calls_++; fprintf(stderr, "[stub %s]\n", name); } \
    } while (0)

#ifdef __cplusplus
extern "C" {
#endif

/* AllocConsole */
TNP_STUB uint32_t CCALL AllocConsole_c(void)
{
    TNP_STUBLOG("AllocConsole");
    return 0;
}

/* auxGetDevCapsA */
TNP_STUB uint32_t CCALL auxGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("auxGetDevCapsA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* auxGetNumDevs */
TNP_STUB uint32_t CCALL auxGetNumDevs_c(void)
{
    TNP_STUBLOG("auxGetNumDevs");
    return 0;
}

/* auxGetVolume */
TNP_STUB uint32_t CCALL auxGetVolume_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("auxGetVolume");
    (void)a0; (void)a1;
    return 0;
}

/* auxSetVolume */
TNP_STUB uint32_t CCALL auxSetVolume_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("auxSetVolume");
    (void)a0; (void)a1;
    return 0;
}

/* AVIFileExit */
TNP_STUB uint32_t CCALL AVIFileExit_c(void)
{
    TNP_STUBLOG("AVIFileExit");
    return 0;
}

/* AVIFileInit */
TNP_STUB uint32_t CCALL AVIFileInit_c(void)
{
    TNP_STUBLOG("AVIFileInit");
    return 0;
}

/* AVIStreamInfoA */
TNP_STUB uint32_t CCALL AVIStreamInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("AVIStreamInfoA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* AVIStreamLength */
TNP_STUB uint32_t CCALL AVIStreamLength_c(uint32_t a0)
{
    TNP_STUBLOG("AVIStreamLength");
    (void)a0;
    return 0;
}

/* AVIStreamOpenFromFileA */
TNP_STUB uint32_t CCALL AVIStreamOpenFromFileA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("AVIStreamOpenFromFileA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* AVIStreamRead */
TNP_STUB uint32_t CCALL AVIStreamRead_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    TNP_STUBLOG("AVIStreamRead");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

/* AVIStreamReadFormat */
TNP_STUB uint32_t CCALL AVIStreamReadFormat_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("AVIStreamReadFormat");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* AVIStreamRelease */
TNP_STUB uint32_t CCALL AVIStreamRelease_c(uint32_t a0)
{
    TNP_STUBLOG("AVIStreamRelease");
    (void)a0;
    return 0;
}

/* BeginPaint */
TNP_STUB uint32_t CCALL BeginPaint_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("BeginPaint");
    (void)a0; (void)a1;
    return 0;
}

/* ClientToScreen */
TNP_STUB uint32_t CCALL ClientToScreen_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("ClientToScreen");
    (void)a0; (void)a1;
    return 0;
}

/* CompareStringA */
TNP_STUB uint32_t CCALL CompareStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("CompareStringA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* CompareStringW */
TNP_STUB uint32_t CCALL CompareStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("CompareStringW");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* CreateEventA */
TNP_STUB uint32_t CCALL CreateEventA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("CreateEventA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* CreateProcessA */
TNP_STUB uint32_t CCALL CreateProcessA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9)
{
    TNP_STUBLOG("CreateProcessA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9;
    return 0;
}

/* DirectDrawEnumerateA */
TNP_STUB uint32_t CCALL DirectDrawEnumerateA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("DirectDrawEnumerateA");
    (void)a0; (void)a1;
    return 0;
}

/* DirectPlayCreate */
TNP_STUB uint32_t CCALL DirectPlayCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("DirectPlayCreate");
    (void)a0; (void)a1; (void)a2;
    return 0x80004001u; /* DPERR_UNSUPPORTED: no multiplayer yet, and no object is created */
}

/* DirectPlayEnumerateA */
TNP_STUB uint32_t CCALL DirectPlayEnumerateA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("DirectPlayEnumerateA");
    (void)a0; (void)a1;
    return 0x80004001u; /* DPERR_UNSUPPORTED: no multiplayer yet, and no object is created */
}

/* DirectPlayLobbyCreateA */
TNP_STUB uint32_t CCALL DirectPlayLobbyCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("DirectPlayLobbyCreateA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0x80004001u; /* DPERR_UNSUPPORTED: no multiplayer yet, and no object is created */
}

/* EndPaint */
TNP_STUB uint32_t CCALL EndPaint_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("EndPaint");
    (void)a0; (void)a1;
    return 0;
}

/* FillRect */
TNP_STUB uint32_t CCALL FillRect_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("FillRect");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* FindWindowA */
TNP_STUB uint32_t CCALL FindWindowA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("FindWindowA");
    (void)a0; (void)a1;
    return 0;
}

/* FlushFileBuffers */
TNP_STUB uint32_t CCALL FlushFileBuffers_c(uint32_t a0)
{
    TNP_STUBLOG("FlushFileBuffers");
    (void)a0;
    return 0;
}

/* FormatMessageA */
TNP_STUB uint32_t CCALL FormatMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    TNP_STUBLOG("FormatMessageA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

/* FreeConsole */
TNP_STUB uint32_t CCALL FreeConsole_c(void)
{
    TNP_STUBLOG("FreeConsole");
    return 0;
}

/* FreeEnvironmentStringsA */
TNP_STUB uint32_t CCALL FreeEnvironmentStringsA_c(uint32_t a0)
{
    TNP_STUBLOG("FreeEnvironmentStringsA");
    (void)a0;
    return 0;
}

/* FreeEnvironmentStringsW */
TNP_STUB uint32_t CCALL FreeEnvironmentStringsW_c(uint32_t a0)
{
    TNP_STUBLOG("FreeEnvironmentStringsW");
    (void)a0;
    return 0;
}

/* GetACP */
TNP_STUB uint32_t CCALL GetACP_c(void)
{
    TNP_STUBLOG("GetACP");
    return 0;
}

/* GetClientRect */
TNP_STUB uint32_t CCALL GetClientRect_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetClientRect");
    (void)a0; (void)a1;
    return 0;
}

/* GetCommandLineA */
TNP_STUB uint32_t CCALL GetCommandLineA_c(void)
{
    TNP_STUBLOG("GetCommandLineA");
    return 0;
}

/* GetCPInfo */
TNP_STUB uint32_t CCALL GetCPInfo_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetCPInfo");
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
TNP_STUB uint32_t CCALL GetEnvironmentStrings_c(void)
{
    TNP_STUBLOG("GetEnvironmentStrings");
    return 0;
}

/* GetEnvironmentStringsW */
TNP_STUB uint32_t CCALL GetEnvironmentStringsW_c(void)
{
    TNP_STUBLOG("GetEnvironmentStringsW");
    return 0;
}

/* GetExitCodeProcess */
TNP_STUB uint32_t CCALL GetExitCodeProcess_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetExitCodeProcess");
    (void)a0; (void)a1;
    return 0;
}

/* GetFileAttributesA */
TNP_STUB uint32_t CCALL GetFileAttributesA_c(uint32_t a0)
{
    TNP_STUBLOG("GetFileAttributesA");
    (void)a0;
    return 0;
}

/* GetFileInformationByHandle */
TNP_STUB uint32_t CCALL GetFileInformationByHandle_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetFileInformationByHandle");
    (void)a0; (void)a1;
    return 0;
}

/* GetFileType */
TNP_STUB uint32_t CCALL GetFileType_c(uint32_t a0)
{
    TNP_STUBLOG("GetFileType");
    (void)a0;
    return 0;
}

/* GetLocaleInfoA */
TNP_STUB uint32_t CCALL GetLocaleInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("GetLocaleInfoA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetLocaleInfoW */
TNP_STUB uint32_t CCALL GetLocaleInfoW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("GetLocaleInfoW");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetLocalTime */
TNP_STUB uint32_t CCALL GetLocalTime_c(uint32_t a0)
{
    TNP_STUBLOG("GetLocalTime");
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
TNP_STUB uint32_t CCALL GetMenu_c(uint32_t a0)
{
    TNP_STUBLOG("GetMenu");
    (void)a0;
    return 0;
}

/* GetModuleFileNameA */
TNP_STUB uint32_t CCALL GetModuleFileNameA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("GetModuleFileNameA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* GetModuleHandleA */
TNP_STUB uint32_t CCALL GetModuleHandleA_c(uint32_t a0)
{
    TNP_STUBLOG("GetModuleHandleA");
    (void)a0;
    return 0;
}

/* GetOEMCP */
TNP_STUB uint32_t CCALL GetOEMCP_c(void)
{
    TNP_STUBLOG("GetOEMCP");
    return 0;
}

/* GetProcAddress */
TNP_STUB uint32_t CCALL GetProcAddress_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetProcAddress");
    (void)a0; (void)a1;
    return 0;
}

/* GetStartupInfoA */
TNP_STUB uint32_t CCALL GetStartupInfoA_c(uint32_t a0)
{
    TNP_STUBLOG("GetStartupInfoA");
    (void)a0;
    return 0;
}

/* GetStdHandle */
TNP_STUB uint32_t CCALL GetStdHandle_c(uint32_t a0)
{
    TNP_STUBLOG("GetStdHandle");
    (void)a0;
    return 0;
}

/* GetStringTypeA */
TNP_STUB uint32_t CCALL GetStringTypeA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("GetStringTypeA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* GetStringTypeW */
TNP_STUB uint32_t CCALL GetStringTypeW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("GetStringTypeW");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetSystemPaletteEntries */
TNP_STUB uint32_t CCALL GetSystemPaletteEntries_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("GetSystemPaletteEntries");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* GetSystemTime */
TNP_STUB uint32_t CCALL GetSystemTime_c(uint32_t a0)
{
    TNP_STUBLOG("GetSystemTime");
    (void)a0;
    return 0;
}

/* GetTimeZoneInformation */
TNP_STUB uint32_t CCALL GetTimeZoneInformation_c(uint32_t a0)
{
    TNP_STUBLOG("GetTimeZoneInformation");
    (void)a0;
    return 0;
}

/* GetUserDefaultLCID */
TNP_STUB uint32_t CCALL GetUserDefaultLCID_c(void)
{
    TNP_STUBLOG("GetUserDefaultLCID");
    return 0;
}

/* GetVersion */
TNP_STUB uint32_t CCALL GetVersion_c(void)
{
    TNP_STUBLOG("GetVersion");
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
TNP_STUB uint32_t CCALL GetWindowLongA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetWindowLongA");
    (void)a0; (void)a1;
    return 0;
}

/* GetWindowRect */
TNP_STUB uint32_t CCALL GetWindowRect_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GetWindowRect");
    (void)a0; (void)a1;
    return 0;
}

/* GlobalAlloc */
TNP_STUB uint32_t CCALL GlobalAlloc_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("GlobalAlloc");
    (void)a0; (void)a1;
    return 0;
}

/* GlobalFree */
TNP_STUB uint32_t CCALL GlobalFree_c(uint32_t a0)
{
    TNP_STUBLOG("GlobalFree");
    (void)a0;
    return 0;
}

/* GlobalMemoryStatus */
TNP_STUB uint32_t CCALL GlobalMemoryStatus_c(uint32_t a0)
{
    TNP_STUBLOG("GlobalMemoryStatus");
    (void)a0;
    return 0;
}

/* GlobalSize */
TNP_STUB uint32_t CCALL GlobalSize_c(uint32_t a0)
{
    TNP_STUBLOG("GlobalSize");
    (void)a0;
    return 0;
}

/* HeapAlloc */
TNP_STUB uint32_t CCALL HeapAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("HeapAlloc");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* HeapCreate */
TNP_STUB uint32_t CCALL HeapCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("HeapCreate");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* HeapDestroy */
TNP_STUB uint32_t CCALL HeapDestroy_c(uint32_t a0)
{
    TNP_STUBLOG("HeapDestroy");
    (void)a0;
    return 0;
}

/* HeapFree */
TNP_STUB uint32_t CCALL HeapFree_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("HeapFree");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* HeapReAlloc */
TNP_STUB uint32_t CCALL HeapReAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("HeapReAlloc");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* HeapSize */
TNP_STUB uint32_t CCALL HeapSize_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("HeapSize");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ICClose */
TNP_STUB uint32_t CCALL ICClose_c(uint32_t a0)
{
    TNP_STUBLOG("ICClose");
    (void)a0;
    return 0;
}

/* ICDecompress */
TNP_STUB uint32_t CCALL ICDecompress_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("ICDecompress");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* ICLocate */
TNP_STUB uint32_t CCALL ICLocate_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("ICLocate");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* ICSendMessage */
TNP_STUB uint32_t CCALL ICSendMessage_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("ICSendMessage");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* IsBadCodePtr */
TNP_STUB uint32_t CCALL IsBadCodePtr_c(uint32_t a0)
{
    TNP_STUBLOG("IsBadCodePtr");
    (void)a0;
    return 0;
}

/* IsBadReadPtr */
TNP_STUB uint32_t CCALL IsBadReadPtr_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("IsBadReadPtr");
    (void)a0; (void)a1;
    return 0;
}

/* IsBadWritePtr */
TNP_STUB uint32_t CCALL IsBadWritePtr_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("IsBadWritePtr");
    (void)a0; (void)a1;
    return 0;
}

/* IsValidCodePage */
TNP_STUB uint32_t CCALL IsValidCodePage_c(uint32_t a0)
{
    TNP_STUBLOG("IsValidCodePage");
    (void)a0;
    return 0;
}

/* IsValidLocale */
TNP_STUB uint32_t CCALL IsValidLocale_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("IsValidLocale");
    (void)a0; (void)a1;
    return 0;
}

/* joyGetDevCapsA */
TNP_STUB uint32_t CCALL joyGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("joyGetDevCapsA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* joyGetNumDevs */
TNP_STUB uint32_t CCALL joyGetNumDevs_c(void)
{
    TNP_STUBLOG("joyGetNumDevs");
    return 0;
}

/* joyGetPosEx */
TNP_STUB uint32_t CCALL joyGetPosEx_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("joyGetPosEx");
    (void)a0; (void)a1;
    return 0;
}

/* KillTimer */
TNP_STUB uint32_t CCALL KillTimer_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("KillTimer");
    (void)a0; (void)a1;
    return 0;
}

/* LCMapStringA */
TNP_STUB uint32_t CCALL LCMapStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("LCMapStringA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* LCMapStringW */
TNP_STUB uint32_t CCALL LCMapStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("LCMapStringW");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* LoadLibraryA */
TNP_STUB uint32_t CCALL LoadLibraryA_c(uint32_t a0)
{
    TNP_STUBLOG("LoadLibraryA");
    (void)a0;
    return 0;
}

/* LocalFree */
TNP_STUB uint32_t CCALL LocalFree_c(uint32_t a0)
{
    TNP_STUBLOG("LocalFree");
    (void)a0;
    return 0;
}

/* lstrcpyA */
TNP_STUB uint32_t CCALL lstrcpyA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("lstrcpyA");
    (void)a0; (void)a1;
    return 0;
}

/* lstrlenA */
TNP_STUB uint32_t CCALL lstrlenA_c(uint32_t a0)
{
    TNP_STUBLOG("lstrlenA");
    (void)a0;
    return 0;
}

/* MapViewOfFile */
TNP_STUB uint32_t CCALL MapViewOfFile_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("MapViewOfFile");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* mciGetErrorStringA */
TNP_STUB uint32_t CCALL mciGetErrorStringA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("mciGetErrorStringA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* mciSendCommandA */
TNP_STUB uint32_t CCALL mciSendCommandA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("mciSendCommandA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* midiOutPrepareHeader */
TNP_STUB uint32_t CCALL midiOutPrepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("midiOutPrepareHeader");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiOutReset */
TNP_STUB uint32_t CCALL midiOutReset_c(uint32_t a0)
{
    TNP_STUBLOG("midiOutReset");
    (void)a0;
    return 0;
}

/* midiOutShortMsg */
TNP_STUB uint32_t CCALL midiOutShortMsg_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("midiOutShortMsg");
    (void)a0; (void)a1;
    return 0;
}

/* midiOutUnprepareHeader */
TNP_STUB uint32_t CCALL midiOutUnprepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("midiOutUnprepareHeader");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamClose */
TNP_STUB uint32_t CCALL midiStreamClose_c(uint32_t a0)
{
    TNP_STUBLOG("midiStreamClose");
    (void)a0;
    return 0;
}

/* midiStreamOpen */
TNP_STUB uint32_t CCALL midiStreamOpen_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("midiStreamOpen");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* midiStreamOut */
TNP_STUB uint32_t CCALL midiStreamOut_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("midiStreamOut");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamPause */
TNP_STUB uint32_t CCALL midiStreamPause_c(uint32_t a0)
{
    TNP_STUBLOG("midiStreamPause");
    (void)a0;
    return 0;
}

/* midiStreamPosition */
TNP_STUB uint32_t CCALL midiStreamPosition_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("midiStreamPosition");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamProperty */
TNP_STUB uint32_t CCALL midiStreamProperty_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("midiStreamProperty");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* midiStreamRestart */
TNP_STUB uint32_t CCALL midiStreamRestart_c(uint32_t a0)
{
    TNP_STUBLOG("midiStreamRestart");
    (void)a0;
    return 0;
}

/* midiStreamStop */
TNP_STUB uint32_t CCALL midiStreamStop_c(uint32_t a0)
{
    TNP_STUBLOG("midiStreamStop");
    (void)a0;
    return 0;
}

/* MoveFileA */
TNP_STUB uint32_t CCALL MoveFileA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("MoveFileA");
    (void)a0; (void)a1;
    return 0;
}

/* MultiByteToWideChar */
TNP_STUB uint32_t CCALL MultiByteToWideChar_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("MultiByteToWideChar");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* OpenFileMappingA */
TNP_STUB uint32_t CCALL OpenFileMappingA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("OpenFileMappingA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* OutputDebugStringA */
TNP_STUB uint32_t CCALL OutputDebugStringA_c(uint32_t a0)
{
    TNP_STUBLOG("OutputDebugStringA");
    (void)a0;
    return 0;
}

/* PeekNamedPipe */
TNP_STUB uint32_t CCALL PeekNamedPipe_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("PeekNamedPipe");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* RaiseException */
TNP_STUB uint32_t CCALL RaiseException_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("RaiseException");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* RegCloseKey */
TNP_STUB uint32_t CCALL RegCloseKey_c(uint32_t a0)
{
    TNP_STUBLOG("RegCloseKey");
    (void)a0;
    return 0;
}

/* RegOpenKeyExA */
TNP_STUB uint32_t CCALL RegOpenKeyExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("RegOpenKeyExA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* RegQueryValueExA */
TNP_STUB uint32_t CCALL RegQueryValueExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("RegQueryValueExA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* ReleaseDC */
TNP_STUB uint32_t CCALL ReleaseDC_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("ReleaseDC");
    (void)a0; (void)a1;
    return 0;
}

/* ReplyMessage */
TNP_STUB uint32_t CCALL ReplyMessage_c(uint32_t a0)
{
    TNP_STUBLOG("ReplyMessage");
    (void)a0;
    return 0;
}

/* ResetEvent */
TNP_STUB uint32_t CCALL ResetEvent_c(uint32_t a0)
{
    TNP_STUBLOG("ResetEvent");
    (void)a0;
    return 0;
}

/* RtlUnwind */
TNP_STUB uint32_t CCALL RtlUnwind_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("RtlUnwind");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* SendMessageA */
TNP_STUB uint32_t CCALL SendMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("SendMessageA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* SetConsoleCtrlHandler */
TNP_STUB uint32_t CCALL SetConsoleCtrlHandler_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("SetConsoleCtrlHandler");
    (void)a0; (void)a1;
    return 0;
}

/* SetConsoleTitleA */
TNP_STUB uint32_t CCALL SetConsoleTitleA_c(uint32_t a0)
{
    TNP_STUBLOG("SetConsoleTitleA");
    (void)a0;
    return 0;
}

/* SetEndOfFile */
TNP_STUB uint32_t CCALL SetEndOfFile_c(uint32_t a0)
{
    TNP_STUBLOG("SetEndOfFile");
    (void)a0;
    return 0;
}

/* SetEnvironmentVariableA */
TNP_STUB uint32_t CCALL SetEnvironmentVariableA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("SetEnvironmentVariableA");
    (void)a0; (void)a1;
    return 0;
}

/* SetEvent */
TNP_STUB uint32_t CCALL SetEvent_c(uint32_t a0)
{
    TNP_STUBLOG("SetEvent");
    (void)a0;
    return 0;
}

/* SetForegroundWindow */
TNP_STUB uint32_t CCALL SetForegroundWindow_c(uint32_t a0)
{
    TNP_STUBLOG("SetForegroundWindow");
    (void)a0;
    return 0;
}

/* SetHandleCount */
TNP_STUB uint32_t CCALL SetHandleCount_c(uint32_t a0)
{
    TNP_STUBLOG("SetHandleCount");
    (void)a0;
    return 0;
}

/* SetRect */
TNP_STUB uint32_t CCALL SetRect_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("SetRect");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* SetStdHandle */
TNP_STUB uint32_t CCALL SetStdHandle_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("SetStdHandle");
    (void)a0; (void)a1;
    return 0;
}

/* SetTimer */
TNP_STUB uint32_t CCALL SetTimer_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("SetTimer");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* SetUnhandledExceptionFilter */
TNP_STUB uint32_t CCALL SetUnhandledExceptionFilter_c(uint32_t a0)
{
    TNP_STUBLOG("SetUnhandledExceptionFilter");
    (void)a0;
    return 0;
}

/* SetWindowLongA */
TNP_STUB uint32_t CCALL SetWindowLongA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("SetWindowLongA");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* SetWindowPos */
TNP_STUB uint32_t CCALL SetWindowPos_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    TNP_STUBLOG("SetWindowPos");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

/* SetWindowTextA */
TNP_STUB uint32_t CCALL SetWindowTextA_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("SetWindowTextA");
    (void)a0; (void)a1;
    return 0;
}

/* SystemParametersInfoA */
TNP_STUB uint32_t CCALL SystemParametersInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("SystemParametersInfoA");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* TerminateProcess */
TNP_STUB uint32_t CCALL TerminateProcess_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("TerminateProcess");
    (void)a0; (void)a1;
    return 0;
}

/* UnhandledExceptionFilter */
TNP_STUB uint32_t CCALL UnhandledExceptionFilter_c(uint32_t a0)
{
    TNP_STUBLOG("UnhandledExceptionFilter");
    (void)a0;
    return 0;
}

/* UnmapViewOfFile */
TNP_STUB uint32_t CCALL UnmapViewOfFile_c(uint32_t a0)
{
    TNP_STUBLOG("UnmapViewOfFile");
    (void)a0;
    return 0;
}

/* VirtualAlloc */
TNP_STUB uint32_t CCALL VirtualAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    TNP_STUBLOG("VirtualAlloc");
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

/* VirtualFree */
TNP_STUB uint32_t CCALL VirtualFree_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("VirtualFree");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* WaitForInputIdle */
TNP_STUB uint32_t CCALL WaitForInputIdle_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("WaitForInputIdle");
    (void)a0; (void)a1;
    return 0;
}

/* WaitForSingleObject */
TNP_STUB uint32_t CCALL WaitForSingleObject_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("WaitForSingleObject");
    (void)a0; (void)a1;
    return 0;
}

/* WideCharToMultiByte */
TNP_STUB uint32_t CCALL WideCharToMultiByte_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    TNP_STUBLOG("WideCharToMultiByte");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
    return 0;
}

/* WinExec */
TNP_STUB uint32_t CCALL WinExec_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("WinExec");
    (void)a0; (void)a1;
    return 0;
}

/* WriteConsoleA */
TNP_STUB uint32_t CCALL WriteConsoleA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    TNP_STUBLOG("WriteConsoleA");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

/* ws2_32.bind */
TNP_STUB uint32_t CCALL ws2_32_bind_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("ws2_32_bind");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ws2_32.closesocket */
TNP_STUB uint32_t CCALL ws2_32_closesocket_c(uint32_t a0)
{
    TNP_STUBLOG("ws2_32_closesocket");
    (void)a0;
    return 0;
}

/* ws2_32.gethostbyname */
TNP_STUB uint32_t CCALL ws2_32_gethostbyname_c(uint32_t a0)
{
    TNP_STUBLOG("ws2_32_gethostbyname");
    (void)a0;
    return 0;
}

/* ws2_32.gethostname */
TNP_STUB uint32_t CCALL ws2_32_gethostname_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("ws2_32_gethostname");
    (void)a0; (void)a1;
    return 0;
}

/* ws2_32.getsockname */
TNP_STUB uint32_t CCALL ws2_32_getsockname_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("ws2_32_getsockname");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ws2_32.htonl */
TNP_STUB uint32_t CCALL ws2_32_htonl_c(uint32_t a0)
{
    TNP_STUBLOG("ws2_32_htonl");
    (void)a0;
    return 0;
}

/* ws2_32.htons */
TNP_STUB uint32_t CCALL ws2_32_htons_c(uint32_t a0)
{
    TNP_STUBLOG("ws2_32_htons");
    (void)a0;
    return 0;
}

/* ws2_32.inet_addr */
TNP_STUB uint32_t CCALL ws2_32_inet_addr_c(uint32_t a0)
{
    TNP_STUBLOG("ws2_32_inet_addr");
    (void)a0;
    return 0;
}

/* ws2_32.inet_ntoa */
TNP_STUB uint32_t CCALL ws2_32_inet_ntoa_c(uint32_t a0)
{
    TNP_STUBLOG("ws2_32_inet_ntoa");
    (void)a0;
    return 0;
}

/* ws2_32.sendto */
TNP_STUB uint32_t CCALL ws2_32_sendto_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    TNP_STUBLOG("ws2_32_sendto");
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

/* ws2_32.socket */
TNP_STUB uint32_t CCALL ws2_32_socket_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    TNP_STUBLOG("ws2_32_socket");
    (void)a0; (void)a1; (void)a2;
    return 0;
}

/* ws2_32.WSACleanup */
TNP_STUB uint32_t CCALL ws2_32_WSACleanup_c(void)
{
    TNP_STUBLOG("ws2_32_WSACleanup");
    return 0;
}

/* ws2_32.WSAStartup */
TNP_STUB uint32_t CCALL ws2_32_WSAStartup_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("ws2_32_WSAStartup");
    (void)a0; (void)a1;
    return 0;
}

/* timeBeginPeriod */
uint32_t CCALL timeBeginPeriod_c(uint32_t uPeriod)
{
    TNP_STUBLOG("timeBeginPeriod");
    (void)uPeriod;
    return TIMERR_NOERROR;
}

/* timeEndPeriod */
uint32_t CCALL timeEndPeriod_c(uint32_t uPeriod)
{
    TNP_STUBLOG("timeEndPeriod");
    (void)uPeriod;
    return TIMERR_NOERROR;
}

/* timeGetDevCaps */
uint32_t CCALL timeGetDevCaps_c(uint32_t a0, uint32_t a1)
{
    TNP_STUBLOG("timeGetDevCaps");
    (void)a0; (void)a1;
    return TIMERR_NOERROR;
}

#ifdef __cplusplus
}
#endif