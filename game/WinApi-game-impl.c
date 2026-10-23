/**
 *
 *  Copyright (C) 2026 mxvisor
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy of
 *  this software and associated documentation files (the "Software"), to deal in
 *  the Software without restriction, including without limitation the rights to
 *  use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 *  of the Software, and to permit persons to whom the Software is furnished to do
 *  so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *
 */

/* Real behaviour for the Take No Prisoners Win32 imports that the copied
 * Septerra shim does not provide.  The SDK (WinApi-stubs.c) holds weak
 * stubs; every strong definition here overrides its stub.  Functions are
 * added as runtime testing demands.
 *
 * Guest pointers: the recompiled code stores 32-bit addresses (host value
 * minus pointer_offset).  Arguments arrive as raw uint32_t, so convert with
 * GUEST_PTR / GUEST_VAL. */

#include "WinApi-game.h"
#include "WinApi.h"
#include "Game_memory.h"
#include "CLIB.h"
#include "Game_runtime.h"
#include "WinApi-registry.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(PTROFS_64BIT)
/* pointer_offset: Game_memory.h */
#define GUEST_MEM(a) ((void *)(uintptr_t)((a) ? ((uint64_t)(a) + pointer_offset) : 0))
#define GUEST_ADDR(p) ((uint32_t)((p) ? ((uintptr_t)(p) - pointer_offset) : 0))
#else
#define GUEST_MEM(a) ((void *)(uintptr_t)(a))
#define GUEST_ADDR(p) ((uint32_t)(uintptr_t)(p))
#endif

/* The Mplayer client and the like: nothing to start here.  The command goes
 * to the log; ERROR_FILE_NOT_FOUND is what Windows returns without it. */
uint32_t CCALL WinExec_c(uint32_t a0, uint32_t a1)
{
    (void)a1;
    fprintf(stderr, "WinExec: not started: %s\n", (a0 != 0) ? (const char *)GUEST_MEM(a0) : "");
    return 2; /* ERROR_FILE_NOT_FOUND */
}

/* MIDI music (midi_active, off by default; the CD tracks are the score): no
 * MIDI output here, so opening a stream fails the way it does on a machine
 * without a MIDI device, and the game turns MIDI music off. */
uint32_t CCALL midiStreamOpen_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    if (a0 != 0) *(uint32_t *)GUEST_MEM(a0) = 0;
    return 6; /* MMSYSERR_NODRIVER */
}

uint32_t CCALL GetWindowLongA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL SetWindowLongA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL GetClientRect_c(uint32_t a0, uint32_t a1)
{
    (void)a0;
    if (a1 != 0)
    {
        uint32_t *r = (uint32_t*)GUEST_MEM(a1);
        r[0] = r[1] = r[4] = r[5] = 0;
        r[2] = 640; r[3] = 480;
    }
    return 1;
}

uint32_t CCALL GetWindowRect_c(uint32_t a0, uint32_t a1)
{
    (void)a0;
    if (a1 != 0)
    {
        uint32_t *r = (uint32_t*)GUEST_MEM(a1);
        r[0] = r[1] = r[4] = r[5] = 0;
        r[2] = 640; r[3] = 480;
    }
    return 1;
}

uint32_t CCALL SendMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL SetForegroundWindow_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL SystemParametersInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL SetWindowTextA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL SetTimer_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 1;
}

uint32_t CCALL KillTimer_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL BeginPaint_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL EndPaint_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL FillRect_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 1;
}

uint32_t CCALL SetEnvironmentVariableA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL CompareStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 2; /* CSTR_EQUAL */
}

uint32_t CCALL CompareStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 2;
}

uint32_t CCALL RaiseException_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL GetFileInformationByHandle_c(uint32_t a0, uint32_t a1)
{
    (void)a0;
    if (a1 != 0)
    {
        memset(GUEST_MEM(a1), 0, 52); /* BY_HANDLE_FILE_INFORMATION size approx */
    }
    return 1;
}

/* Strong definitions for Win32 imports needed by recompiled code (asm bridges).
 * These override the weak stubs in WinApi-game.c. */

uint32_t CCALL AllocConsole_c(void)
{
    return 0;
}

uint32_t CCALL ClientToScreen_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL CreateProcessA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9;
    return 0;
}

uint32_t CCALL DirectPlayCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0x80004001u; /* DPERR_UNSUPPORTED */
}

uint32_t CCALL DirectPlayEnumerateA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0x80004001u; /* DPERR_UNSUPPORTED */
}

uint32_t CCALL DirectPlayLobbyCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0x80004001u; /* DPERR_UNSUPPORTED */
}

uint32_t CCALL FindWindowA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL FormatMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

uint32_t CCALL FreeConsole_c(void)
{
    return 0;
}

uint32_t CCALL GetDC_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL GetExitCodeProcess_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL GetMenu_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL GetSystemPaletteEntries_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL LCMapStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL LCMapStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL MapViewOfFile_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

uint32_t CCALL midiOutPrepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiOutReset_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiOutShortMsg_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL midiOutUnprepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamClose_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiStreamOut_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamPause_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiStreamPosition_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamProperty_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamRestart_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiStreamStop_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL MoveFileA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL OpenFileMappingA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL PeekNamedPipe_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL ReleaseDC_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL ReplyMessage_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL RtlUnwind_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL SetConsoleCtrlHandler_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL SetConsoleTitleA_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL SetRect_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 1;
}

uint32_t CCALL SetWindowPos_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 1;
}

uint32_t CCALL TerminateProcess_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL UnmapViewOfFile_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL WaitForInputIdle_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL WriteConsoleA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 1;
}

uint32_t CCALL ws2_32_bind_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL ws2_32_closesocket_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_gethostbyname_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_gethostname_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL ws2_32_getsockname_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL ws2_32_htonl_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_htons_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_inet_addr_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_inet_ntoa_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_sendto_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL ws2_32_socket_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL ws2_32_WSACleanup_c(void)
{
    return 0;
}

uint32_t CCALL ws2_32_WSAStartup_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

/* Drives: C: is the hard disk, D: the game CD */

/* GetDriveTypeA */
uint32_t CCALL GetDriveTypeA_c(uint32_t a0)
{
    const char *p = (const char *)GUEST_MEM(a0);
    fprintf(stderr, "GetDriveTypeA_c: %s\n", p ? p : "(null)");
    fprintf(stdout, ">>> GetDriveTypeA_c: '%s'\n", p ? p : "(null)");
    fflush(stdout);
    if (p == NULL) return 1;
    switch (toupper((unsigned char)p[0])) {
        case 'C': return 3; /* DRIVE_FIXED */
        case 'D': return 5; /* DRIVE_CDROM */
        default: return 1;  /* DRIVE_NO_ROOT_DIR */
    }
}

/* GetLogicalDriveStringsA */
uint32_t CCALL GetLogicalDriveStringsA_c(uint32_t a0, uint32_t a1)
{
    static const char drives[] = "C:\\\0D:\\\0";
    fprintf(stderr, "GetLogicalDriveStringsA_c: a0=%u, a1=%u\n", a0, a1);
    if (a1 == 0 || a0 < sizeof(drives)) return (uint32_t)sizeof(drives);
    memcpy(GUEST_MEM(a1), drives, sizeof(drives));
    ((char *)GUEST_MEM(a1))[sizeof(drives)] = 0;
    return (uint32_t)(sizeof(drives) - 1);
}

/* GetVolumeInformationA */
uint32_t CCALL GetVolumeInformationA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    const char *root = a0 ? (const char *)GUEST_MEM(a0) : "";
    fprintf(stdout, ">>> GetVolumeInformationA_c: root='%s'\n", root);
    fflush(stdout);
    fprintf(stderr, "GetVolumeInformationA_c: root='%s'\n", root);
    if (toupper((unsigned char)root[0]) != 'D') { Winapi_SetLastError(3); return 0; }
    if (a1 && a2) { strncpy((char *)GUEST_MEM(a1), "TNP", a2); ((char *)GUEST_MEM(a1))[a2 - 1] = 0; }
    if (a3) *(uint32_t *)GUEST_MEM(a3) = 0x07B20100u;  /* Original CD serial number */
    if (a4) *(uint32_t *)GUEST_MEM(a4) = 255;
    if (a5) *(uint32_t *)GUEST_MEM(a5) = 0x1; /* FS_CASE_IS_PRESERVED */
    if (a6 && a7) { strncpy((char *)GUEST_MEM(a6), "CDFS", a7); ((char *)GUEST_MEM(a6))[a7 - 1] = 0; }
    return 1;
}

#ifdef __cplusplus
}
#endif

void Game_WinStart(void)
{
    fprintf(stderr, "Game_RuntimeInit complete, data_root='%s'\n", Game_DataRoot());

    /* the only key the game reads is its DirectPlay application key: PakDirs, the
     * space-separated directories searched for game files (the installed directory);
     * the game also auto-registers TNP.VPK and maps.vpk.  GAME_PAKDIRS overrides. */
    const char *pakdirs = getenv("GAME_PAKDIRS");
    Winapi_RegistrySetString("HKLM\\SOFTWARE\\Microsoft\\DirectPlay\\Applications\\Take No Prisoners", "PakDirs",
                             (pakdirs != NULL) ? pakdirs : "tnp tnp.vpk");
}
